#include <unity.h>
#include <inklink/protocol/TransportAddress.hpp>
#include <inklink/protocol/Packet.hpp>
#include <inklink/protocol/PacketSerializer.hpp>
#include <inklink/protocol/PacketParser.hpp>
#include <inklink/protocol/PacketType.hpp>
#include <inklink/protocol/PacketBuilder.hpp>
#include <inklink/protocol/PacketPriority.hpp>
#include <inklink/protocol/CodecHeartbeatMessage.hpp>

using namespace inklink::protocol;

void setUp() {}
void tearDown() {}

static TransportAddress addr(uint8_t suffix)
{
    return TransportAddress(TransportAddress::Address{{0, 0, 0, 0, 0, suffix}});
}

void test_packet_round_trip()
{
    Heartbeat heartBeat;

    heartBeat.batteryLevel = 20;
    heartBeat.deviceId = DeviceId(1);
    heartBeat.latencyMs = 30;
    heartBeat.timestamp = 40;

    auto packet = PacketBuilder()
                      .type(PacketType::HEARTBEAT)
                      .priority(PacketPriority::CRITICAL)
                      .source(DeviceId(1))
                      .destination(DeviceId(2))
                      .sequence(55)
                      .payload(CodecHeartbeatMessage::encode(heartBeat))
                      .build();

    TEST_ASSERT_TRUE(packet.isOk());

    auto bytes = PacketSerializer::serialize(packet.value());

    TEST_ASSERT_TRUE(bytes.isOk());
    TEST_ASSERT_LESS_OR_EQUAL(MAX_PACKET_SIZE, bytes.value().size());

    auto parsed = PacketParser::parse(bytes.value());

    TEST_ASSERT_TRUE(parsed.isOk());
    TEST_ASSERT_EQUAL_UINT8(static_cast<uint8_t>(PacketType::HEARTBEAT), static_cast<uint8_t>(parsed.value().getHeader().type));

    auto decoded = CodecHeartbeatMessage::decodeHeartbeat(parsed.value().getPayload());

    TEST_ASSERT_TRUE(decoded.isOk());
    TEST_ASSERT_EQUAL_UINT16(20, decoded.value().batteryLevel);
    TEST_ASSERT_EQUAL_UINT16(30, decoded.value().latencyMs);
    TEST_ASSERT_EQUAL_UINT32(40, decoded.value().timestamp);
    TEST_ASSERT_EQUAL_UINT32(1, decoded.value().deviceId.value());
}

void test_parser_rejects_corrupted_crc()
{
    Heartbeat heartBeat;

    heartBeat.batteryLevel = 20;
    heartBeat.deviceId = DeviceId(1);
    heartBeat.latencyMs = 30;
    heartBeat.timestamp = 40;

    auto packet = PacketBuilder()
                      .type(PacketType::HEARTBEAT)
                      .priority(PacketPriority::CRITICAL)
                      .source(DeviceId(1))
                      .destination(DeviceId(2))
                      .sequence(55)
                      .payload(CodecHeartbeatMessage::encode(heartBeat))
                      .build();

    auto bytes = PacketSerializer::serialize(packet.value());
    TEST_ASSERT_TRUE(bytes.isOk());

    bytes.value()[3] ^= 0xFF;

    auto parsed = PacketParser::parse(bytes.value());

    TEST_ASSERT_FALSE(parsed.isOk());
    TEST_ASSERT_EQUAL_UINT8(static_cast<uint8_t>(Result::INVALID_CRC), static_cast<uint8_t>(parsed.error()));
}


int main(int argc, char **argv)
{
    UNITY_BEGIN();
    RUN_TEST(test_packet_round_trip);
    RUN_TEST(test_parser_rejects_corrupted_crc);
    return UNITY_END();
}