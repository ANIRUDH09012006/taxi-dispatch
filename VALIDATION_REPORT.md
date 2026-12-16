# Validation report

MSVC Release configuration completed successfully with C++17, CMake and Windows SDK. CTest result: 1/1 passed.

The fixed-seed benchmark used 2,500 nodes, 4,900 directed edges, 250 taxis and 180 identical pickup queries. Repeated Dijkstra took 5,491.71 ms; optimized reverse-graph Dijkstra took 89.2552 ms; measured speedup was 61.5281×. Every query returned the same taxi ID and ETA in both implementations: 180/180 matches, 0 mismatches, 100.0% correctness.

The benchmark is synthetic and does not represent production traffic. Runtime is wall-clock time on the local Windows Release build and can vary with machine load.

## Advanced synthetic milestone

Verified C++17 routing APIs, exact dynamic-availability dispatch, and spatial queries on two simulated traffic snapshots; [reproduction and evidence](ADVANCED_ROUTING.md).

OpenStreetMap demo: 139 nodes, 197 directed edges, 60/60 cross-algorithm route agreements. [Setup and limits](OSM_DEMO.md).
