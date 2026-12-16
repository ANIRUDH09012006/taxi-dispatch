# Taxi Dispatch — CV pointers

**Title:** Graph-Based Taxi Allocation and Route Optimization Engine

**Description:** Implemented a C++17 shortest-path core for deterministic taxi assignment on directed weighted graphs.

- Built and verified a Release C++17 dispatch core with Dijkstra routing and reversed-graph full-search assignment; 1/1 CTest passed under MSVC 19.44.
- Implemented deterministic ETA/taxi-ID tie breaking, positive-edge validation, overflow guards and unreachable-node handling.
- Added repeated-search and full-search baselines with a correctness fixture; large-scale speedup metrics remain pending benchmark execution.

**Stack:** C++17, CMake, MSVC, Windows SDK, STL, CTest.
