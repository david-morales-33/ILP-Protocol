#include <unity.h>
#include <inklink/protocol/TransportAddress.hpp>
#include <inklink/protocol/Packet.hpp>
#include <inklink/protocol/PacketSerializer.hpp>
#include <inklink/protocol/PacketParser.hpp>
#include <inklink/protocol/PacketType.hpp>
#include <inklink/protocol/PacketBuilder.hpp>
#include <inklink/protocol/PacketPriority.hpp>

using namespace inklink::protocol;

void setUp() {}
void tearDown() {}

static TransportAddress addr(uint8_t suffix)
{
    return TransportAddress(TransportAddress::Address{{0, 0, 0, 0, 0, suffix}});
}

void test_packet_round_trip()
{

    auto packet = PacketBuilder()
                      .type(PacketType::OPERATION)
                      .priority(PacketPriority::CRITICAL)
                      .source(DeviceId(1))
                      .destination(DeviceId(2))
                      .sequence(55)
                      .build();

    TEST_ASSERT_TRUE(packet.isOk());
    auto bytes = PacketSerializer::serialize(packet.value());
    TEST_ASSERT_TRUE(bytes.isOk());
    TEST_ASSERT_LESS_OR_EQUAL(MAX_PACKET_SIZE, bytes.value().size());

    auto parsed = PacketParser::parse(bytes.value());
    TEST_ASSERT_TRUE(parsed.isOk());
    TEST_ASSERT_EQUAL_UINT8(static_cast<uint8_t>(PacketType::OPERATION), static_cast<uint8_t>(parsed.value().getHeader().type));

    // auto decoded = ProtocolCodec::decodePedalState(parsed.value().getPayload());
    // TEST_ASSERT_TRUE(decoded.isOk());
    // TEST_ASSERT_TRUE(decoded.value().pressed());
    // TEST_ASSERT_EQUAL_UINT16(1000, decoded.value().pressure());
    // TEST_ASSERT_EQUAL_UINT32(7, decoded.value().generation());
}

int main(int argc, char **argv)
{
    UNITY_BEGIN();
    RUN_TEST(test_packet_round_trip);
    return UNITY_END();
}