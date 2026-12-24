# Benchmark protocol

No measurements yet. Record commit, build flags, CPU, OS, memory, network topology,
seed and workload mix. Use release builds, warm up first and publish raw samples
from five independent runs. Include book depth and cancellation rate.
Report commands/s, p50/p95/p99 enqueue-to-result latency and peak RSS separately
from API latency. For the chain, count confirmed transactions per second and
measure mine-to-peer-validation delay using one monotonic observer clock.
