# OpenStreetMap routing demo

The Python standard-library adapter reads a local OSM XML extract, keeps selected motoring road classes, converts ways into directed edges, and delegates route computation to a C++17 JSON-lines CLI. The CLI validates early Dijkstra paths against A* and bidirectional Dijkstra costs. Unreachable routes return null ETA and an empty path. Use the offline interactive HTML to select and highlight a route.

```bash
g++ -O3 -std=c++17 -Iinclude src/dispatch.cpp src/route_cli.cpp -o /tmp/dispatch-route
python tests/test_osm_demo.py /tmp/dispatch-route
curl -fL 'https://api.openstreetmap.org/api/0.6/map?bbox=77.188,28.547,77.193,28.552' -o /tmp/taxi-demo.osm
python tools/osm_demo.py /tmp/taxi-demo.osm /tmp/dispatch-route --html /tmp/taxi-route.html
```

Open the generated HTML locally. The CLI input protocol is: node and edge counts; integer x/y coordinates per node; directed u/v/seconds per edge; query count; u/v per route query. Node indices are zero-based. Output is one JSON object per query with from, to, eta_s and path.

## Executed validation

The downloaded New Delhi XML snapshot was 273,560 bytes (SHA-256 8f969c2659942c50de1648b17ff5fbf3ef6f833d8cb49c4219d3f69f6aebead5). The importer produced 139 nodes and 197 directed edges. Three algorithms agreed for all 60 fixed-seed route requests; 11 reachable route paths also reconciled with their edge sums. Generated HTML was 13,612 bytes. The adapter passed a separate synthetic one-way end-to-end test covering CLI and HTML generation. Download snapshots may change; the raw extract and generated HTML are not redistributed here.

Road geometry: [© OpenStreetMap contributors, ODbL](https://www.openstreetmap.org/copyright). Travel time is estimated at an assumed uniform 30 km/h, not compared against GPS timings. Bounding-box truncation, basic road/access filtering, absence of turn restrictions and omitted live traffic can affect reachability and road realism. This is a local JSON-lines interface, not a deployed HTTP API.
