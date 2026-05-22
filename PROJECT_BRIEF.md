# Project Brief

Project: StarStream
Gap: Typical telemetry demos skip high-rate ingest mechanics and bounded queue behavior for large satellite fleets.
Stack: C++17, bounded queue, typed telemetry schema, deterministic sink aggregation
Data: generated in-process for 10,000 simulated satellites and 100,000 total telemetry packets

Build:
1. Generate typed telemetry frames for 10,000 satellites.
2. Enqueue frames through a bounded stream buffer.
3. Aggregate the latest state and packet counts per satellite.
4. Emit deterministic throughput and drop summaries.

Benchmark against: toy telemetry demos without queue pressure or aggregation discipline
Success: processes 100,000 telemetry packets with zero drops while preserving per-satellite state and explicit throughput accounting
