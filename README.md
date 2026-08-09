# InkLink Protocol

**Versión:** 1.0  
**Protocolo:** InkLink Communication Protocol v1  
**Lenguaje de referencia:** C++17  
**Plataforma de referencia:** ESP32 / PlatformIO  
**Tipo:** Librería independiente de protocolo *wire*

---

## Tabla de Contenidos

1. [Visión General](#1-visión-general)
2. [Responsabilidad de la Librería](#2-responsabilidad-de-la-librería)
3. [Principios de Diseño](#3-principios-de-diseño)
4. [Arquitectura y Dependencias](#4-arquitectura-y-dependencias)
5. [Wire Format](#5-wire-format)
6. [Packet Header](#6-packet-header)
7. [Payload](#7-payload)
8. [Constantes del Protocolo](#8-constantes-del-protocolo)
9. [Tipos de Paquete](#9-tipos-de-paquete)
10. [Prioridades](#10-prioridades)
11. [Mensajes del Protocolo](#11-mensajes-del-protocolo)
12. [Serialización Binaria](#12-serialización-binaria)
13. [CRC16](#13-crc16)
14. [Construcción y Parseo de Paquetes](#14-construcción-y-parseo-de-paquetes)
15. [Manejo de Errores](#15-manejo-de-errores)
16. [Flujo de Comunicación](#16-flujo-de-comunicación)
17. [Versionado y Compatibilidad](#17-versionado-y-compatibilidad)
18. [Estructura de la Librería](#18-estructura-de-la-librería)
19. [Uso Independiente](#19-uso-independiente)
20. [Relación con InkLink SDK](#20-relación-con-inklink-sdk)
21. [Reglas para Extender el Protocolo](#21-reglas-para-extender-el-protocolo)

---

# 1. Visión General

**InkLink Protocol** define el formato binario utilizado para intercambiar información entre dispositivos del ecosistema InkLink.

El protocolo es deliberadamente independiente del SDK y del medio de transporte. Su función es responder una pregunta concreta:

> **¿Cómo se representan los mensajes InkLink como una secuencia determinista de bytes y cómo se reconstruyen esos mensajes a partir de los bytes recibidos?**

El protocolo no decide cómo se transmite un paquete.

Por lo tanto:

```text
                InkLink SDK
                     │
                     ▼
              InkLink Protocol
                     │
                     ▼
                ByteBuffer
                     │
          ┌──────────┼──────────┐
          ▼          ▼          ▼
       ESP-NOW      BLE       Serial
```

El mismo paquete binario puede viajar sobre diferentes transportes sin modificar su representación.

---

# 2. Responsabilidad de la Librería

La librería es responsable exclusivamente de la capa de protocolo.

### Incluye

- definición del formato binario;
- encabezado de paquetes;
- tipos de mensajes;
- prioridades;
- flags;
- identificadores de dispositivo;
- versiones del protocolo;
- DTOs pertenecientes al protocolo;
- serialización;
- deserialización;
- lectura y escritura binaria;
- validación estructural;
- validación de tamaños;
- validación de versión;
- validación de `magic`;
- cálculo y validación de CRC16;
- construcción de paquetes;
- parseo de paquetes;
- representación de errores de protocolo.

### No incluye

- ESP-NOW;
- BLE;
- Wi-Fi;
- Serial;
- Arduino;
- GPIO;
- almacenamiento;
- descubrimiento como servicio;
- pairing como servicio;
- lógica de negocio;
- máquinas de estado del dispositivo;
- drivers de hardware;
- retransmisiones;
- gestión de conexiones;
- timers;
- UI.

La librería puede utilizarse, por ejemplo, desde:

```text
Firmware ESP32
Desktop application
Mobile application
CLI
Testing tools
Otro SDK
Backend
Simulador
```

---

# 3. Principios de Diseño

## 3.1 Independencia del transporte

El protocolo no debe conocer el transporte utilizado.

Esto es válido:

```text
Protocol
   │
   └──> bytes
```

Y el transporte decide posteriormente:

```text
bytes ──> ESP-NOW
bytes ──> BLE
bytes ──> Serial
bytes ──> TCP
```

---

## 3.2 Determinismo

Una misma estructura debe producir exactamente la misma secuencia de bytes.

Por ejemplo:

```cpp
PedalState state;
```

debe producir un payload determinista.

Esto permite:

- comunicación entre implementaciones diferentes;
- pruebas de compatibilidad;
- debugging mediante hex dumps;
- implementación futura en otros lenguajes;
- almacenamiento/reproducción de paquetes.

---

## 3.3 Endianness explícito

Los valores numéricos del protocolo se serializan en **big-endian (network byte order)**.

Ejemplo:

```text
uint16_t 0x1234

12 34
```

No debe dependerse del endianness de la CPU.

---

## 3.4 Tamaños explícitos

El protocolo utiliza tipos de tamaño conocido:

```cpp
uint8_t
uint16_t
uint32_t
uint64_t
int8_t
int16_t
...
```

No deben utilizarse tipos cuyo tamaño pueda variar entre plataformas para definir el wire format.

---

## 3.5 Separación entre protocolo y dominio

Un objeto del protocolo representa información que debe cruzar la red.

Ejemplos:

```text
PedalState
MachineConfiguration
PairingRequest
PairingResponse
PairingComplete
```

El SDK puede convertir estos objetos en modelos de dominio más ricos, pero el protocolo no debe depender de esos modelos.

---

# 4. Arquitectura y Dependencias

La dirección de dependencia es:

```text
┌─────────────────────────┐
│       Aplicación        │
└────────────┬────────────┘
             │
             ▼
┌─────────────────────────┐
│      InkLink SDK        │
│       / core            │
└────────────┬────────────┘
             │
             ▼
┌─────────────────────────┐
│    InkLink Protocol     │
│                         │
│ serialization           │
│ packet format           │
│ messages                │
│ CRC                     │
└─────────────────────────┘
```

El protocolo **nunca depende del SDK**.

Esto permite utilizarlo directamente:

```cpp
#include <inklink/protocol/Protocol.hpp>
```

sin incluir el resto del proyecto.

---

# 5. Wire Format

Todo paquete InkLink está compuesto por:

```text
Packet
├── PacketHeader
└── Payload
```

El `PacketHeader` tiene tamaño fijo.

El payload tiene tamaño variable.

```text
┌─────────────────────────────────────────────────────────────┐
│                     PacketHeader (28 bytes)                  │
├──────────┬──────────┬──────────┬──────────┬──────────────────┤
│ magic    │ version  │ type     │ flags    │ priority         │
│ 2 bytes  │ 1 byte   │ 1 byte   │ 1 byte   │ 1 byte           │
├──────────┴──────────┴──────────┴──────────┴──────────────────┤
│ sequence │ source (DeviceId)   │ destination (DeviceId)      │
│ 2 bytes  │ 8 bytes             │ 8 bytes                     │
├──────────┼─────────────────────┼─────────────────────────────┤
│ payloadSize │ crc16                                          │
│ 2 bytes     │ 2 bytes                                        │
├─────────────┴────────────────────────────────────────────────┤
│                     Payload (0-222 bytes)                     │
│                    Binario / big-endian                       │
└──────────────────────────────────────────────────────────────┘
```

> **Nota:** el tamaño máximo total definido por el protocolo es 250 bytes. Con un header de 28 bytes, el payload máximo resultante es 222 bytes.

### Tamaño total

```text
PACKET_HEADER_SIZE + payloadSize <= MAX_PACKET_SIZE
```

Por tanto:

```text
28 + payloadSize <= 250
```

y:

```text
payloadSize <= 222
```

El límite final debe respetarse independientemente del transporte.

---

# 6. Packet Header

El encabezado contiene la información necesaria para interpretar y validar el paquete.

| Campo | Tamaño | Descripción |
|---|---:|---|
| `magic` | 2 bytes | Identificador del protocolo |
| `protocolVersion` | 1 byte | Versión del wire protocol |
| `type` | 1 byte | Tipo de mensaje |
| `flags` | 1 byte | Flags de control |
| `priority` | 1 byte | Prioridad del paquete |
| `sequence` | 2 bytes | Número secuencial |
| `source` | 8 bytes | `DeviceId` origen |
| `destination` | 8 bytes | `DeviceId` destino |
| `payloadSize` | 2 bytes | Tamaño del payload |
| `crc16` | 2 bytes | Verificación de integridad |

**Total: 28 bytes**

---

## 6.1 Magic

El protocolo utiliza:

```text
PACKET_MAGIC = 0x494C
```

Los bytes ASCII correspondientes son:

```text
0x49 = I
0x4C = L
```

Por lo tanto:

```text
"IL"
```

El campo permite identificar rápidamente que los bytes recibidos corresponden al protocolo InkLink.

---

## 6.2 Protocol Version

Versión actual:

```text
PROTOCOL_VERSION = 1
```

La versión permite detectar paquetes incompatibles antes de intentar interpretar su payload.

---

## 6.3 Type

Identifica qué mensaje contiene el payload.

Ejemplo:

```text
0x08 → PedalState
```

El parser debe validar que el tipo sea conocido antes de delegar la decodificación del payload.

---

## 6.4 Flags

Permite transportar información adicional de control sin modificar la estructura principal del header.

Los flags deben utilizarse únicamente para semántica propia del protocolo.

No deben utilizarse para transportar información específica de un transporte como ESP-NOW o BLE.

---

## 6.5 Priority

Representa la importancia temporal del paquete.

La prioridad puede ser utilizada posteriormente por el SDK o el transporte para decidir cómo gestionar colas, retransmisiones o congestión.

El protocolo únicamente define su significado.

---

## 6.6 Sequence

Número secuencial asociado al paquete.

Puede utilizarse para:

- correlacionar paquetes;
- detectar duplicados;
- detectar pérdidas;
- ordenar información;
- implementar ACK/NACK;
- depurar comunicación.

El protocolo transporta el número, pero la política de utilización pertenece al SDK o a la capa de transporte.

---

## 6.7 Source y Destination

Cada paquete identifica:

```text
source
destination
```

mediante `DeviceId`.

Esto permite que la dirección lógica del protocolo sea independiente de la dirección física del transporte.

Por ejemplo:

```text
DeviceId
    ↓
ESP-NOW MAC
```

La asociación entre identidad lógica y dirección física pertenece al SDK/transporte, no al protocolo.

---

# 7. Payload

El payload contiene los datos específicos del mensaje.

Ejemplo:

```text
PacketHeader
      │
      ▼
type = PedalState
      │
      ▼
Payload
      │
      ├── pressed
      └── pressure
```

El payload debe ser:

- compacto;
- determinista;
- independiente de padding de C++;
- independiente de alineación de memoria;
- explícitamente serializado.

Nunca se debe hacer:

```cpp
send(reinterpret_cast<uint8_t*>(&object), sizeof(object));
```

porque el layout de una estructura C++ puede depender de:

- padding;
- alignment;
- compilador;
- arquitectura;
- ABI.

En su lugar se utiliza:

```text
Object
  ↓
ByteWriter
  ↓
Payload
```

---

# 8. Constantes del Protocolo

Las principales constantes son:

| Constante | Valor | Significado |
|---|---:|---|
| `PACKET_MAGIC` | `0x494C` | Identificador InkLink |
| `PROTOCOL_VERSION` | `1` | Versión actual |
| `PACKET_HEADER_SIZE` | `28` | Header fijo |
| `MAX_PACKET_SIZE` | `250` | Tamaño máximo total |
| Payload máximo | `222` | 250 - 28 |

Estas constantes forman parte del contrato del wire protocol.

Si una constante modifica la interpretación de los bytes transmitidos, debe considerarse un cambio de protocolo.

---

# 9. Tipos de Paquete

La versión 1 define los siguientes tipos:

| Tipo | Código | Plano | Descripción |
|---|---:|---|---|
| `Unknown` | `0x00` | — | Tipo no reconocido |
| `DiscoveryRequest` | `0x01` | Control | Solicitud de descubrimiento |
| `DiscoveryResponse` | `0x02` | Control | Información del dispositivo |
| `PairingRequest` | `0x03` | Control | Solicitud de vinculación |
| `PairingResponse` | `0x04` | Control | Respuesta de vinculación |
| `PairingComplete` | `0x05` | Control | Confirmación final |
| `Heartbeat` | `0x06` | Operativo | Señal periódica de vida |
| `ConfigurationUpdate` | `0x07` | Operativo | Configuración completa |
| `PedalState` | `0x08` | Operativo | Estado del pedal |
| `Ack` | `0x09` | Control | Confirmación positiva |
| `Nack` | `0x0A` | Control | Confirmación negativa |
| `Diagnostics` | `0x0B` | Bulk | Información diagnóstica |

Los códigos asignados forman parte del contrato binario.

Una vez publicado un protocolo, un código no debe reutilizarse para otro significado.

---

# 10. Prioridades

La versión 1 define cuatro niveles:

| Prioridad | Uso |
|---|---|
| `Critical` | Seguridad, parada, eventos críticos |
| `Realtime` | Estado operativo en tiempo real |
| `Control` | Pairing, discovery, ACK/NACK |
| `Bulk` | Diagnóstico y datos de baja prioridad |

Es importante distinguir:

```text
Protocol Priority
        ≠
Transport Queue Policy
```

El protocolo indica la importancia del mensaje.

El SDK/transporte decide qué hacer con esa información.

---

# 11. Mensajes del Protocolo

La librería contiene DTOs específicos del wire protocol.

### Estado del pedal

```cpp
PedalState
```

Representa el estado transmitido por el pedal.

Su responsabilidad es representar únicamente la información necesaria para el mensaje.

---

### Configuración de máquina

```cpp
MachineConfiguration
```

Representa la configuración operativa que debe conocer la máquina.

La filosofía del protocolo es preferir mensajes de estado completos sobre comandos imperativos.

Por ejemplo:

```text
ConfigurationUpdate
```

representa una configuración.

No se define el protocolo como una colección de comandos de hardware como:

```text
StartMotor
SetVoltage
IncreaseVoltage
DecreaseVoltage
```

La intención es que los dispositivos reciban un estado y decidan cómo aplicarlo.

---

### Pairing

El protocolo define los mensajes:

```text
PairingRequest
PairingResponse
PairingComplete
```

Estos objetos representan los datos intercambiados durante el proceso.

La lógica de pairing pertenece al SDK, mientras que el protocolo define cómo se representan los mensajes.

---

### Otros mensajes

La versión 1 contempla:

```text
DiscoveryRequest
DiscoveryResponse
Heartbeat
Ack
Nack
Diagnostics
```

Los DTOs y sus codecs correspondientes deben permanecer dentro de la librería de protocolo siempre que su estructura sea parte del wire contract.

---

# 12. Serialización Binaria

La serialización se realiza mediante:

```text
Object
   │
   ▼
ByteWriter
   │
   ▼
ByteBuffer
```

La deserialización:

```text
ByteBuffer
   │
   ▼
ByteReader
   │
   ▼
Object
```

---

## 12.1 ByteWriter

`ByteWriter` encapsula la escritura determinista de valores.

Conceptualmente:

```cpp
ByteWriter writer;

writer.writeU8(value);
writer.writeU16(value);
writer.writeU32(value);
writer.writeU64(value);
```

Los valores multibyte se escriben en big-endian.

---

## 12.2 ByteReader

`ByteReader` realiza la operación inversa:

```cpp
ByteReader reader(payload);

auto value = reader.readU16();
```

El reader debe comprobar que existan suficientes bytes antes de leer.

Esto evita lecturas fuera de rango ante paquetes corruptos o malformados.

---

## 12.3 No serializar memoria directamente

Incorrecto:

```cpp
writer.writeBytes(
    reinterpret_cast<const uint8_t*>(&object),
    sizeof(object)
);
```

Correcto:

```cpp
writer.writeU16(object.someValue());
writer.writeU8(object.someFlag());
```

La serialización debe describir explícitamente el wire format.

---

# 13. CRC16

El paquete incluye un campo:

```text
crc16
```

El CRC proporciona una comprobación de integridad frente a corrupción accidental de los bytes.

El algoritmo está encapsulado en:

```cpp
Crc16
```

Conceptualmente:

```cpp
uint16_t crc = Crc16::calculate(buffer);
```

La validación del paquete debe producir un error si el CRC calculado no coincide con el valor recibido.

```text
bytes recibidos
       │
       ▼
   calcular CRC
       │
       ├── coincide ──> paquete válido
       │
       └── diferente ─> InvalidCRC
```

El CRC no proporciona autenticación ni seguridad criptográfica.

Su función es detectar corrupción accidental.

---

# 14. Construcción y Parseo de Paquetes

La librería proporciona tres piezas principales:

```text
PacketBuilder
PacketSerializer
PacketParser
```

---

## 14.1 Construcción

El flujo conceptual es:

```mermaid
sequenceDiagram
    participant App as SDK / App
    participant Builder as PacketBuilder
    participant Codec as ProtocolCodec
    participant Serializer as PacketSerializer

    App->>Codec: encode(Message)
    Codec-->>App: Payload
    App->>Builder: type/source/destination/payload
    Builder-->>App: Packet
    App->>Serializer: serialize(Packet)
    Serializer-->>App: ByteBuffer
```

---

## 14.2 Parseo

Recepción:

```mermaid
sequenceDiagram
    participant Transport as Transport
    participant Parser as PacketParser
    participant Codec as ProtocolCodec
    participant SDK as SDK

    Transport->>Parser: ByteBuffer
    Parser->>Parser: validate header
    Parser->>Parser: validate size
    Parser->>Parser: validate version
    Parser->>Parser: validate CRC
    Parser-->>Transport: Packet
    Transport->>SDK: Packet
    SDK->>Codec: decode(payload)
    Codec-->>SDK: Message
```

El protocolo termina conceptualmente en:

```text
bytes ↔ Packet ↔ Message
```

No ejecuta acciones del dispositivo.

---

# 15. Manejo de Errores

La librería utiliza:

```cpp
Result
Expected<T>
```

para representar operaciones que pueden fallar.

Los errores de protocolo incluyen, entre otros:

```text
Ok
InvalidPacket
InvalidVersion
InvalidMagic
InvalidCRC
InvalidSize
InvalidType
PacketTooLarge
Timeout
DeviceNotFound
TransportError
SafetyStop
Unknown
```

No todos los códigos necesariamente pertenecen exclusivamente al wire format; algunos pueden ser compartidos con capas superiores.

La regla importante es:

> Una función de parseo o deserialización no debe devolver datos ambiguos cuando la entrada es inválida.

Ejemplo conceptual:

```cpp
auto result = PacketParser::parse(bytes);

if (!result)
{
    switch (result.error())
    {
        case Result::InvalidCRC:
            // paquete corrupto
            break;

        case Result::InvalidVersion:
            // protocolo incompatible
            break;

        default:
            // otro error
            break;
    }
}
```

---

# 16. Flujo de Comunicación

Un ciclo completo de transmisión tiene cuatro etapas:

```text
┌───────────────┐
│ Domain / SDK  │
└───────┬───────┘
        │
        │ Message
        ▼
┌────────────────────┐
│ Protocol Codec     │
└─────────┬──────────┘
          │
          │ Payload
          ▼
┌────────────────────┐
│ PacketBuilder      │
│ PacketSerializer   │
└─────────┬──────────┘
          │
          │ ByteBuffer
          ▼
┌────────────────────┐
│ Transport          │
└─────────┬──────────┘
          │
          │ bytes
          ▼
       DEVICE
          │
          ▼
┌────────────────────┐
│ PacketParser       │
└─────────┬──────────┘
          │
          │ Packet
          ▼
┌────────────────────┐
│ Protocol Codec     │
└─────────┬──────────┘
          │
          │ Message
          ▼
┌────────────────────┐
│ Domain / SDK       │
└────────────────────┘
```

El protocolo no participa directamente en:

- selección del transporte;
- reintentos;
- gestión de conexiones;
- timeouts de aplicación;
- ejecución de acciones;
- control de hardware.

---

# 17. Versionado y Compatibilidad

El protocolo contiene explícitamente:

```text
protocolVersion
```

Esto permite detectar incompatibilidades entre implementaciones.

## Regla fundamental

Una versión del protocolo debe tratarse como un contrato.

Cambios que alteran:

- tamaño de campos;
- orden de campos;
- significado de códigos;
- endianness;
- estructura del header;
- interpretación del payload;

son cambios de protocolo y deben documentarse como tales.

---

## Extensión compatible

Cuando sea posible, se deben preferir extensiones que permitan que implementaciones antiguas ignoren información que no conocen.

Ejemplo conceptual:

```text
v1 conoce:
A B C

v2 agrega:
A B C D
```

Esto solamente es válido si el formato y las reglas de parseo permiten explícitamente ese comportamiento.

No se debe asumir compatibilidad automática.

---

# 18. Estructura de la Librería

```text
lib/protocol/
│
├── include/
│   └── inklink/
│       └── protocol/
│           ├── Protocol.hpp
│           ├── Types.hpp
│           ├── Packet.hpp
│           ├── PacketHeader.hpp
│           ├── PacketBuilder.hpp
│           ├── PacketParser.hpp
│           ├── PacketSerializer.hpp
│           ├── PacketType.hpp
│           ├── PacketFlags.hpp
│           ├── PacketPriority.hpp
│           ├── ProtocolMessages.hpp
│           ├── ByteReader.hpp
│           ├── ByteWriter.hpp
│           ├── Crc16.hpp
│           ├── DeviceId.hpp
│           ├── DeviceType.hpp
│           ├── Version.hpp
│           ├── Expected.hpp
│           ├── Result.hpp
│           ├── PedalState.hpp
│           ├── MachineConfiguration.hpp
│           ├── PairingRequest.hpp
│           ├── PairingResponse.hpp
│           └── PairingComplete.hpp
│
├── src/
│   ├── ByteReader.cpp
│   ├── ByteWriter.cpp
│   ├── Crc16.cpp
│   ├── DeviceId.cpp
│   ├── DeviceType.cpp
│   ├── MachineConfiguration.cpp
│   ├── Packet.cpp
│   ├── PacketBuilder.cpp
│   ├── PacketParser.cpp
│   ├── PacketSerializer.cpp
│   ├── PedalState.cpp
│   ├── ProtocolMessages.cpp
│   ├── PairingRequest.cpp
│   ├── PairingResponse.cpp
│   ├── PairingComplete.cpp
│   └── Version.cpp
│
├── library.json
└── README.md
```

---

# 19. Uso Independiente

El punto de entrada público recomendado es:

```cpp
#include <inklink/protocol/Protocol.hpp>
```

También pueden incluirse headers específicos:

```cpp
#include <inklink/protocol/Packet.hpp>
#include <inklink/protocol/PacketParser.hpp>
#include <inklink/protocol/PacketSerializer.hpp>
#include <inklink/protocol/ProtocolMessages.hpp>
```

La librería no requiere:

```cpp
#include <Arduino.h>
#include <WiFi.h>
#include <esp_now.h>
```

Esto permite compilar y probar el protocolo fuera del hardware objetivo.

---

# 20. Relación con InkLink SDK

El SDK utiliza el protocolo como una dependencia.

```text
                 InkLink SDK
                      │
          ┌───────────┴───────────┐
          │                       │
          ▼                       ▼
      Domain / Core          Transport
          │
          │
          ▼
   InkLink Protocol
```

El SDK puede ofrecer una API de alto nivel:

```cpp
pedal.setState(...);
machine.applyConfiguration(...);
```

pero internamente utilizar:

```text
Protocol Message
      ↓
PacketBuilder
      ↓
PacketSerializer
      ↓
ByteBuffer
      ↓
Transport
```

El usuario del SDK no necesita conocer estos detalles.

---

## 20.1 Por qué el protocolo está separado

La separación permite:

### Reutilización

```text
InkLink Protocol
   ├── C++ SDK
   ├── Python tools
   ├── Desktop application
   ├── Firmware
   └── Testing tools
```

### Portabilidad

El protocolo puede implementarse sobre:

```text
ESP-NOW
BLE
Serial
USB
TCP
UDP
```

sin modificar el wire format.

### Evolución independiente

El SDK puede cambiar su arquitectura interna sin modificar necesariamente el protocolo.

De igual forma, una nueva aplicación puede consumir el protocolo sin incorporar todo el SDK.

---

# 21. Reglas para Extender el Protocolo

Antes de agregar un nuevo mensaje, deben responderse estas preguntas:

1. ¿La información realmente debe cruzar el límite del dispositivo?
2. ¿Pertenece al wire protocol o solamente al dominio?
3. ¿Necesita un nuevo `PacketType`?
4. ¿Puede representarse como extensión de un mensaje existente?
5. ¿Cuál es su tamaño máximo?
6. ¿Cuál es su prioridad?
7. ¿Necesita ACK/NACK?
8. ¿Es crítico, realtime, control o bulk?
9. ¿Cómo se serializan sus campos?
10. ¿Cómo se comportará una implementación que no conoce el mensaje?

---

## 21.1 No agregar lógica de negocio al protocolo

Evitar:

```cpp
protocol::Machine::startMotor();
```

Preferir:

```cpp
protocol::MachineConfiguration
```

El protocolo transporta información.

El SDK interpreta esa información y ejecuta la lógica correspondiente.

---

## 21.2 No acoplar el protocolo al hardware

Evitar:

```cpp
protocol::EspNowPacket
protocol::BlePacket
protocol::WifiPacket
```

El protocolo debe trabajar con:

```cpp
Packet
ByteBuffer
DeviceId
```

El transporte decide cómo esos bytes llegan a destino.

---

## 21.3 Mantener el wire format explícito

Toda modificación del formato debe actualizar:

- documentación;
- constantes;
- serializer;
- parser;
- codecs;
- tests;
- versión del protocolo cuando corresponda.

---

# Resumen

InkLink Protocol es la capa responsable del **contrato binario de comunicación** del ecosistema.

Su responsabilidad puede resumirse como:

```text
┌────────────────────────────────────────────┐
│              InkLink Protocol              │
│                                            │
│  Message                                   │
│     ↓                                      │
│  Serialization                             │
│     ↓                                      │
│  Packet                                    │
│     ↓                                      │
│  CRC / Validation                          │
│     ↓                                      │
│  ByteBuffer                                │
│                                            │
│  ByteBuffer                                │
│     ↓                                      │
│  Validation                                │
│     ↓                                      │
│  Packet                                    │
│     ↓                                      │
│  Deserialization                           │
│     ↓                                      │
│  Message                                   │
└────────────────────────────────────────────┘
```

La regla arquitectónica fundamental es:

> **InkLink Protocol define cómo se comunican los dispositivos; InkLink SDK define qué hacen los dispositivos con esa información.**

El protocolo debe permanecer pequeño, determinista, portable y completamente independiente del transporte y de la lógica de negocio.
