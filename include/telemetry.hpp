#ifndef STARSTREAM_TELEMETRY_HPP
#define STARSTREAM_TELEMETRY_HPP

#include <cstdint>

struct SatelliteTelemetry {
    std::uint32_t satellite_id;
    std::uint64_t timestamp_ms;
    double battery_pct;
    double temperature_c;
    double link_margin_db;
    std::uint32_t packets_sent;
};

#endif

