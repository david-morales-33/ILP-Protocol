#include <Arduino.h>
#include <inklink/protocol/PacketBuilder.hpp>
#include <inklink/protocol/Packet.hpp>


using namespace inklink::protocol;

void setup() {
}

void loop() {
        auto packet = PacketBuilder()
        .source(DeviceId())
        .destination(DeviceId())
        .build();
    
}

