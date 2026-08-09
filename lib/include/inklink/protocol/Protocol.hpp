#pragma once

// Public wire-protocol API for InkLink.
// This header intentionally contains no dependency on the SDK core,
// transports, Arduino, ESP32, or application logic.

#include "Types.hpp"
#include "Expected.hpp"
#include "Result.hpp"
#include "DeviceId.hpp"
#include "Version.hpp"
#include "ByteReader.hpp"
#include "ByteWriter.hpp"
#include "Crc16.hpp"
#include "PacketFlags.hpp"
#include "PacketPriority.hpp"
#include "PacketType.hpp"
#include "PacketHeader.hpp"
#include "Packet.hpp"
#include "PacketBuilder.hpp"
#include "PacketParser.hpp"
#include "PacketSerializer.hpp"
#include "PairingRequest.hpp"
#include "PairingResponse.hpp"
#include "PairingComplete.hpp"
#include "ProtocolMessages.hpp"
