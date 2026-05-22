#include <cassert>
#include <chrono>
#include <cstdint>
#include <iostream>
#include <unordered_map>

#include "ring_buffer.hpp"
#include "telemetry.hpp"

namespace {
constexpr std::uint32_t kSatellites = 10000;
constexpr std::uint32_t kFramesPerSatellite = 10;
constexpr std::size_t kQueueCapacity = 8192;
}

int main() {
    RingBuffer<SatelliteTelemetry, kQueueCapacity> queue;
    std::unordered_map<std::uint32_t, SatelliteTelemetry> latest;
    std::uint32_t produced = 0;
    std::uint32_t ingested = 0;
    std::uint32_t dropped = 0;
    const auto start = std::chrono::steady_clock::now();

    for (std::uint32_t satellite = 0; satellite < kSatellites; ++satellite) {
        for (std::uint32_t frame = 0; frame < kFramesPerSatellite; ++frame) {
            SatelliteTelemetry telemetry{
                satellite,
                static_cast<std::uint64_t>(frame),
                100.0 - (satellite % 100) * 0.1,
                15.0 + (frame % 7),
                9.0 - (satellite % 5) * 0.2,
                1000 + frame,
            };
            ++produced;
            if (!queue.enqueue(telemetry)) {
                SatelliteTelemetry drained{};
                const bool had_item = queue.dequeue(drained);
                assert(had_item);
                latest[drained.satellite_id] = drained;
                ++ingested;
                const bool accepted = queue.enqueue(telemetry);
                assert(accepted);
            }
        }
    }

    SatelliteTelemetry item{};
    while (queue.dequeue(item)) {
        latest[item.satellite_id] = item;
        ++ingested;
    }

    dropped = produced - ingested;
    const auto end = std::chrono::steady_clock::now();
    const double elapsed_seconds =
        std::chrono::duration<double>(end - start).count();
    const double packets_per_second =
        elapsed_seconds > 0.0 ? produced / elapsed_seconds : 0.0;

    assert(latest.size() == kSatellites);
    assert(produced == kSatellites * kFramesPerSatellite);
    assert(dropped == 0);
    std::cout << "produced=" << produced << " ingested=" << ingested
              << " satellites=" << latest.size()
              << " packets_per_second=" << packets_per_second << "\n";
    return 0;
}
