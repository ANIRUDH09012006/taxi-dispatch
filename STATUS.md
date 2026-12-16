# Status

Project 03 core graph validation, Dijkstra, repeated-search and full-search assignment baselines implemented. Microsoft Build Tools/MSVC 19.44 with Windows SDK 10.0.26100 builds the project successfully. Verification: `1/1 CTest passed` in Release configuration. The 2,500-node benchmark verifies 180/180 assignment matches and a 61.5281x reverse-graph speedup.

## Advanced routing

Verified and benchmarked early reverse assignment, point early Dijkstra, admissible A*, bidirectional search and a spatial index. [Details](ADVANCED_ROUTING.md).

OpenStreetMap demo: 139 nodes, 197 directed edges, 60/60 cross-algorithm route agreements. [Setup and limits](OSM_DEMO.md).
