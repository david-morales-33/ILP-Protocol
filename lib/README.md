# InkLink Protocol

Standalone C++ implementation of the InkLink wire protocol.

## Responsibility

This library owns the binary representation exchanged between InkLink devices:

- packet framing and header validation;
- deterministic binary serialization/deserialization;
- CRC16;
- packet/message types and priorities;
- protocol-level DTOs such as `PedalState`, `MachineConfiguration` and pairing messages;
- protocol version and size limits.

It intentionally has **no dependency on** the SDK core, ESP32, Arduino, ESP-NOW, BLE, Serial or any transport.

## Dependency direction

```text
inklink-sdk / core
       |
       v
inklink-protocol
```

The protocol can therefore be reused by firmware, desktop tools, tests or another SDK implementation.

## Public entry point

```cpp
#include <inklink/protocol/Protocol.hpp>
```

Individual headers under `include/inklink/protocol/` can also be included when desired.
