# Taxi Dispatch — CV pointers

**Title:** Graph-Based Taxi Allocation and Route Optimization Engine — C++17, CMake, MSVC, Windows SDK, STL, CTest

**Description:** Implemented a C++17 shortest-path core for deterministic taxi assignment on directed weighted graphs.

- Built a C++17 directed-graph taxi allocator with repeated and reverse-graph Dijkstra, achieving 100.0% taxi-ID/ETA agreement across 180/180 benchmark queries.
- Reduced synthetic dispatch runtime from 5,491.71 ms to 89.2552 ms across 2,500 nodes, 4,900 roads and 250 taxis, delivering a measured 61.5281× speedup.
- Hardened route assignment with deterministic ETA/taxi-ID tie breaking, positive-edge validation, overflow guards and unreachable-node handling; verified 1/1 CTest pass.
- Packaged a reproducible CMake/MSVC Release benchmark with fixed seed 42 and recorded zero mismatches, while documenting synthetic-runtime limitations.

## Advanced benchmark | C++17, STL, graph search

- Matched all 360 synthetic taxi assignments and ETAs by checking early reverse search against two Dijkstra baselines.
- Reduced nominal dispatch time from 35.07 ms to 3.19 ms (11.01×) versus cached full reverse Dijkstra on 180 synthetic requests.
- Matched 1,080 point-routing ETAs using early Dijkstra, admissible A* and bidirectional Dijkstra against full forward search.
- Verified 360 spatial-index queries against exhaustive scanning with 250 taxis and per-request availability updates.

[Scope and reproduction](ADVANCED_ROUTING.md).

OpenStreetMap demo: 139 nodes, 197 directed edges, 60/60 cross-algorithm route agreements. [Setup and limits](OSM_DEMO.md).
