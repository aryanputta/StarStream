# StarStream

StarStream is a C++ telemetry ingestion system for large satellite fleets. It simulates 10,000 satellites producing 100,000 telemetry frames, batches them through a bounded circular queue, and aggregates per-satellite state at the sink.

## Gap

Space-networking interview questions often ask for real-time telemetry system design, but most student projects stop at toy API servers instead of showing high-rate ingestion structure, bounded queues, and typed message schemas.

## Stack

- C++17
- Custom bounded stream queue
- Protobuf schema file for message contract

## Quickstart

```bash
make
make test
```

## Benchmark Target

- Ingest and validate 100,000 telemetry packets in a single run
- Zero dropped packets
- Explicit packets-per-second output from the benchmark harness
