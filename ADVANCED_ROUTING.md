# Advanced directed taxi routing

C++17 public interfaces in `include/advanced.hpp`: `Router::shortest` (optional A*), `Router::bidirectional`, `Router::assign_early`, and `TaxiIndex::box`. Build one immutable forward/reverse snapshot per road-weight update, provide current availability per assignment, and rebuild the separate box index when availability changes. The box is diagnostic, not a filter on exact assignment. The additive local route CLI returns ETAs and node paths.

A* uses Manhattan distance times the minimum integer edge-cost/distance ratio for this graph, a consistent lower bound (possibly zero). Bidirectional search runs in forward/reverse graphs and stops at the sum of the minimum frontier distances. Early assignment continues through tied ETAs and selects the smallest taxi ID. Disconnected directed graph checks include unreachable paths and unavailable taxis.

## Reproduce

```bash
g++ -std=c++17 -O3 -Iinclude src/dispatch.cpp tests/test_dispatch.cpp -o /tmp/dispatch-core
/tmp/dispatch-core
g++ -std=c++17 -O3 -Iinclude src/dispatch.cpp tests/advanced_dispatch.cpp -o /tmp/dispatch-advanced
/tmp/dispatch-advanced
/tmp/dispatch-advanced benchmark
```

## Measured synthetic benchmark

Single Linux GCC 14.2 Release run, 2,500 nodes, 9,800 directed edges, 250 taxi records, and 180 requests per traffic snapshot. Traffic triples affected link weights in the second snapshot; taxi availability changes deterministically for each query. Graph/snapshot creation is excluded from query timings. Timings include assignment candidate handling. Peak benchmark subprocess RSS was 8,064 KiB, including the full comparative run. Workload sizes tested are not capacity limits.

- 360/360 assignments and ETAs matched exhaustive per-taxi forward Dijkstra and cached full reverse searches.
- 1,080/1,080 point-algorithm ETAs matched full forward Dijkstra (three algorithms across both snapshots); 360/360 spatial box results matched scanning.
- Nominal total assignment time: 8,213.79 ms naive / 35.0735 ms cached full reverse / 3.18674 ms early reverse. Early was 11.01× faster than the cached optimized baseline.
- Congested totals: 8,818.42 / 32.3087 / 1.89907 ms respectively (17.01× versus cached full reverse).
- Nominal point-run times: full 39.7173 ms, early 20.5386 ms, A* 8.38659 ms, bidirectional 17.5601 ms. Congested values in [CSV](advanced_benchmark.csv).

This is a synthetic timing comparison, not field traffic, GPS or live operational accuracy. The separate [OSM demo](OSM_DEMO.md) provides a local JSON-lines API and route visualization; hosted service and GPS validation remain outstanding. Original Windows benchmark files and metrics remain recognizable alongside this separate 9,800-edge experiment.
