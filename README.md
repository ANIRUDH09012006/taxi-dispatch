# Graph-Based Taxi Allocation & Route Optimization Engine
**Implementation specification v1.0 · Project 03 · repository: taxi-dispatch**

> Coding model: extend the existing C++17 prototype, preserving its baseline and independent historical results. Do not replace with Python, a real ride-hailing clone, paid map APIs or machine learning.

## 1. Mind map, problem and existing measured evidence

```text
Weighted city graph + available taxi snapshot + pickup request
  → adjacency list + reverse graph + taxi index
  ├─ baseline A: Dijkstra separately per taxi
  ├─ baseline B: full reverse Dijkstra then select taxi
  └─ optimized: early-stop reverse Dijkstra + parent reconstruction
  → verify exact nearest taxi, ETA and route
  → benchmark comparisons + scalability + CSV + optional local report
```

Motivation: a ride dispatch query should find the reachable taxi with minimum weighted travel time, without exploring irrelevant roads. This is a DSA/IT project, not a commercial dispatch solution. Source CV Pack p.133 reports 35% runtime improvement for a taxi aggregator using minimum graph spanning algorithms. MST generally does not preserve arbitrary shortest paths; use Dijkstra, the correct weighted shortest-path method. Independent existing archive taxi_dispatch.zip (Library ID libfile_a65e551fb96081919c4ebda79fabba7f), contains main.cpp, README.md, results.csv, example.txt. Preserve the existing files read-only as legacy/ if supplied; otherwise recreate algorithm below. Existing results were measured on a 50×50 synthetic undirected grid, 2,500 vertices, 4,900 undirected roads, 60 independent queries per scenario, median 5 runs:
| Taxi count | Full Dijkstra batch ms | Early-stop batch ms | Reduction | Speedup | Matches |
|---:|---:|---:|---:|---:|---:|
|10|14.032|0.843|93.989%|16.637×|60/60|
|50|13.011|0.245|98.116%|53.088×|60/60|
|100|13.425|0.130|99.030%|103.077×|60/60|
These are prior prototype results, not guaranteed on a different machine. Timings were static allocation + ETA only; no route construction or taxi index setup. Do not change history or use it as a new result. Goal: verify all algorithms, make benchmark stronger, handle realistic static directed graph and optional dynamic occupancy simulation.

## Execution contract for the coding agent (read before writing code)

You are the implementer, not the architect. Follow project-specific settings when they differ from a shared default. At the beginning of each coding session, inspect existing files and STATUS.md; preserve working code, run the next outstanding gate, and write all required source files rather than returning pseudocode. Use the exact public interfaces and artifacts listed below; if a spec requires a minor implementation detail not explicitly named, choose the simplest deterministic implementation that satisfies its tests and document the decision. Treat this document as the authoritative task specification. Implement the required MVP in the stated order. Do not silently change the dataset, split, metric, algorithm, requirements, or deliverable format. If a required source is inaccessible, implement and test the offline fixtures, mark the real-data stage BLOCKED, provide the exact acquisition instruction, and do not invent results. Do not ask for decisions already fixed here. Ask only for unavailable inputs, permission, or an incompatibility that cannot be resolved safely. Optional features are not release blockers and must not delay the core pipeline.

### Global constraints and engineering conventions

- Target a normal Windows 10/11 or Linux laptop, Python 3.11 (64-bit), CPU only, 4+ logical cores, approximately 8 GB RAM; C++ project uses C++17. No billing, credits, keys, commercial API, mandatory GPU, cloud deployment, or paid service. Internet is needed once for public data/dependency/model downloads; all subsequent processing works locally. Manual download is acceptable. Respect source licenses, attribution, and terms; no secret keys, scraped paywalls, or private company data.
- Default project directory is the exact slug in this spec. Each project is independently runnable, with its own virtual environment and Git repository. Never depend on another project being installed. Path handling with pathlib or std::filesystem; relative to repo root, not a hard-coded user's home path. UTF-8. On Windows execute commands in PowerShell; use quoted paths and python -m forms. Avoid admin privileges.
- Data policy: raw sources are immutable. Write derived data to data/processed or outputs only; gitignore .venv, raw/cache data, models/weights, generated large files, .env, and personal details. Keep compact fixtures, source manifest, code, config, tests, small example outputs. Do not redistribute third-party data/models unless license permits. No real personally identifying healthcare or customer data. Do not upload input data externally.
- Reproducibility: seed 42 unless stated otherwise. Store model parameters, row counts at every filter, data split definitions, SHA-256 inputs, code revision (or unknown), OS, CPU, RAM if known, dependency versions and wall-clock measurements. Save every run in outputs/runs/<run_id>/, with run_id UTC YYYYMMDDTHHMMSSZ plus a unique suffix. Do not overwrite prior run. JSON must be valid (no NaN/Infinity; use null). CSV headers stable. Numeric metrics include units and denominator.
- For Python use explicit typing of public functions, docstrings with inputs/outputs, logging, clear user-facing error and nonzero exit status on invalid data, bounded memory, zero silent exception handlers. Keep business logic out of UI; UI invokes functions or reads verified artifacts. All dependency installs stay in .venv. Commit requirements.txt (initial tested version set listed per project) and create requirements-lock.txt using python -m pip freeze after a working installation. If a compatible patch is needed, record the reason in CHANGELOG.md; don't silently change library algorithms.
- CPU default max four workers; avoid concurrent model jobs and oversubscription. Set OMP_NUM_THREADS=4, OPENBLAS_NUM_THREADS=4, MKL_NUM_THREADS=4 before importing numeric packages if applicable (or use threadpoolctl); offer --threads 1..4. Free disk check before large download; no unlimited retries, huge model downloads or full-corpus RAM loading. Record actual resource usage/time; estimates are not claims.
- Every stage writes explicit artifacts. Validate schemas, ranges, foreign keys/duplicate rules where applicable; don't mix fixtures with real-data outputs. A test fixture may demonstrate logic only, never a CV-scale outcome. Distinguish run modes fixture, public_data, and synthetic_benchmark in run metadata and UI.
- For ML fit all preprocessing, feature selection, thresholds, scalers and models using training data only; validation selects configuration; test is held out, never used to optimize. Deduplicate or group BEFORE splitting where indicated. Report both successes and failures. Never tune data, labels, cherry-pick subsets or change the definition of a target to hit a CV number. Report realistic performance with baseline and uncertainty/limitations. No real-world operational cost or user-adoption claims from simulation.
- Use small numbered commits or progress checklist after each gate. Keep STATUS.md updated: phase, PASS/FAIL/BLOCKED, command run, output file, issue, next step. No placeholder code, unimplemented TODO in mandatory paths, fabricated log output, or claiming a test ran when it did not. A blocked data download does not excuse missing fixture tests.

### Standard report contract

Create outputs/runs/<run_id>/manifest.json with at least:
```json
{"run_id":"20261216T120000Z-a1","project":"PROJECT_SLUG","mode":"fixture","seed":42,"started_at_utc":"2026-12-16T12:00:00Z","sources":[{"path":"data/raw/input.csv","sha256":"<computed>","rows":null,"url":"<source>","license":"<verified or unknown>"}],"config":{},"environment":{"python_or_compiler":"<actual>","platform":"<actual>","cpu":"<actual>","threads":4},"status":"PASS|FAIL|BLOCKED"}
```
Create metrics.json, report.md, and any project-specific tables/charts. metrics.json includes actual numeric metrics, metric definition, baseline, sample sizes, split/mode, and whether benchmark target was met (true/false/null). report.md summarizes scope, method, preprocessing, metrics/baselines, checks, failure cases, hardware, elapsed time and limitations, with source attribution. cv_evidence.md includes one to three one-line XYZ bullets (Accomplished X, measured by Y, by doing Z), matched to artifact/metric keys. Only produce achievement language for successfully measured independent runs; otherwise mark as TARGET / NOT YET VERIFIED. The original CV numbers are reference benchmarks only. Do not assert a prior internship, organization deployment or savings.

### Mandatory completion sequence

1. Create repository tree, README with setup/commands, config, .gitignore, STATUS.md, small deterministic fixtures; implement testable modules before UI.
2. Write tests for normal + edge cases before/alongside module implementation; run fixture tests and fix regressions.
3. Implement data adapter and schema checks; acquire real public data where required, generate manifest, validate counts. If source absent, continue fixture development but mark the corresponding experiment blocked.
4. Implement reference/baseline then improved approach; run verification gate; save raw metrics and charts.
5. Connect UI only to tested interfaces; test empty input/error states, restart persistence, and sample workflow. No UI hard-coded figures.
6. Run complete command suite from clean checkout/environment; generate results and evidence; report exact commands, failures, and limitations. No success claim based solely on compiling or model fit.

**Python setup** (omit for C++): `python -m venv .venv`; Windows PowerShell `.\.venv\Scripts\Activate.ps1` or run `.\.venv\Scripts\python.exe` directly; Linux/macOS `source .venv/bin/activate`; `python -m pip install -r requirements.txt`; `python -m pytest -q`. UI via `python -m streamlit run app.py --server.address 127.0.0.1`. Do not expose the local server publicly.



## 2. Stack and scope

Mandatory C++17 only for code/algorithm, standard library: vector, queue, unordered_map, optional, tuple, random, chrono, algorithm, fstream, string, filesystem, limits, stdexcept. CMake 3.16+ build, g++ (MinGW-w64 via MSYS2 on Windows or system GCC on Linux), clang++ or Visual Studio C++ if available. Use CTest plus custom simple CHECK macro (throw/assert in all build modes; standard assert disabled by NDEBUG). No Boost, external JSON dependencies, paid Maps, REST API, or web server; no live location or driver tracking. Use CSV contracts and a plain Markdown report for MVP. Optional Python only for charting NOT DSA implementation (or generate static HTML/SVG via C++ file output; no web dependencies). Default integer edge costs and 64-bit distances, positive weights strictly required, no traffic updates in primary benchmark.

```text
taxi-dispatch/
  README.md STATUS.md .gitignore CMakeLists.txt
  legacy/  # existing source/CSV if supplied; never edited
  include/dispatch/types.hpp graph.hpp algorithms.hpp io.hpp benchmark.hpp simulation.hpp
  src/graph.cpp algorithms.cpp io.cpp benchmark.cpp simulation.cpp main.cpp report.cpp
  tests/test_graph.cpp test_dispatch.cpp test_oracle.cpp test_benchmark.cpp
  tests/fixtures/roads.csv taxis.csv requests.csv
  configs/benchmark.csv
  outputs/runs/<run_id>/
  docs/algorithm.md docs/complexity.md
```

CMake: add_library(dispatch_core ... excluding main.cpp); target_include_directories(dispatch_core PUBLIC include); target_compile_features(... cxx_std_17); add_executable(taxi_dispatch src/main.cpp); link dispatch_core; enable_testing(); add_executable(dispatch_tests tests/...); add_test(NAME dispatch_tests COMMAND dispatch_tests). Warning flags -Wall -Wextra -Wpedantic for GCC/Clang, /W4 for MSVC. Release build -O3 (or CMake Release defaults, record actual flags); test debug with sanitizers where available: address, undefined behavior. Same binary, flags, graph, taxi array, query sequence for all baselines. Never time a debug baseline vs optimized release.

## 3. Data model and I/O

```cpp
using NodeId = int32_t;
using TaxiId = int32_t;
using Seconds = int64_t;
constexpr Seconds INF = std::numeric_limits<Seconds>::max()/4;
struct Edge {NodeId to; Seconds weight;};
struct Taxi {TaxiId id; NodeId node; bool available;};
struct Assignment {std::optional<TaxiId> taxi_id; std::optional<Seconds> eta_s;};
struct Route {std::vector<NodeId> nodes; Seconds travel_s;};
struct SearchStats {uint64_t settled_nodes, edges_relaxed, heap_pushes, heap_pops;};
```
No implicit negative IDs or integer overflows; validate node in [0,V), unique taxi IDs >=0, weight >0 and <=1e9, ensure V*max_weight < INF. Use INF checks before addition. No reachable taxi -> null/null. Pickup already contains available taxi -> ETA=0. When ETA tied choose lowest taxi ID (not order position). Handle multiple taxis at same node, unique taxi IDs; unavailable filtered. Distances in seconds; node count and undirected edges vs directed arcs reported separately.

CSV inputs (header, UTF-8; restrict values numeric/boolean; reject bad/missing fields, no silent partial rows):
- roads.csv: from,to,travel_s; directed edge; undirected generator stores each undirected road as two arcs; allow parallel arcs, choose valid minimum in path verification. CLI --nodes defines graph V, including isolated nodes.
- taxis.csv: taxi_id,node,available (0/1).
- requests.csv: request_id,pickup_node (independent static queries).
- optional events.csv: request_id,arrival_s,pickup_node,destination_node (separate simulation).

Graph class: Graph(size_t nodes), add_directed(from,to,w), add_undirected(a,b,w), adjacency(), reversed() -> Graph (each original u→v weight w becomes v→u), validate. TaxiIndex builds vector<optional<TaxiId>> min available ID at each node for static snapshot; build O(V+T). On snapshot changed rebuild (timed separately); optional occupancy simulation maintains min ID multiset, not mandatory.

Generate primary data: seed mt19937(42), V=side², node r*side+c, horizontal and vertical neighbor edges, each weight uniform_int_distribution<int>(10,120), undirected; side=50, taxis counts 10,50,100, uniform nodes with duplicates allowed; for each scenario generate 60 pickup nodes independently once, reuse across algorithms. Use sequential RNG as legacy (graph then taxis then pickups per count) if exact source reproduction desired; save generated inputs for each config so cross-platform random implementation differences don't invalidate fairness. Secondary scenarios side 20,100,200; taxi counts 1,10,50,100,500 (cap repeated baseline at side<=100, taxi<=100; report not-run reason); seed list [42,43,44], use 120 queries and directed graph fixture, sparse-density tests. No real route data required. Report synthetic, no actual rider ETA or business KPIs.

## 4. Implement algorithms in order

### A — generic Dijkstra and oracle

Signature dijkstra(const Graph&, NodeId src, optional<NodeId> target, SearchStats*) -> SearchResult{vector<Seconds> dist, vector<NodeId> parent}; parent initialized -1. priority_queue<pair<Seconds,NodeId>,vector<...>,greater<...>> min-heap. Initialize dist[src]=0. Pop; skip stale entries if du!=dist[u]; increment settled. If target==u stop. For each outgoing edge: if du+w improves dist[v], update parent[v]=u, push. Strict inequality ensures stable parent, weights positive. Never use visited with discovery (finalize at pop). Return disconnected INF.

For small graphs <=30 nodes, implement independent Floyd-Warshall: initialize dist[i][i]=0, multiedge min, INF no edge; triple loop k,i,j with INF guard. Expected nearest = min tuple(distance[taxi.node][pickup], taxi.id) among available reachable taxis. Validate all algorithms on 100 seeded random tiny directed/undirected disconnected graphs. Oracle independent of Dijkstra. Complexity O(V³) for test only.

### B — baselines (do not weaken)

assign_repeated(graph,taxis,pickup,stats): for each available taxi, run forward Dijkstra taxi.node→pickup (early stop at target permitted), keep min (eta,id). ETA null if no route. Baseline A O(T*(V+E)log V) in worst case.
assign_full(reverse_graph,taxis,pickup,stats): run full Dijkstra from pickup on reversed graph, scan available taxis and choose min (dist[node],id). This is stronger baseline B O((V+E)log V+T). For undirected graph reverse equals original. Base timing does NOT include reverse graph construction or taxi input loading. If no taxis, both may return immediately. Ensure same behavior for all.

### C — optimized query (core)

assign_early(reverse_graph,index,pickup,stats, optional parents):
1. Initialize d[] INF, parent[] -1, set pickup distance 0, push.
2. Pop minimum (du,u); skip stale; if best exists and du>best_eta break. Examine indexed min available TaxiId at u; update lexicographic (du,id). Do not stop immediately at first taxi: other equal-distance nodes may have smaller ID.
3. Relax incoming original edges (outgoing reverse). Skip candidate if best exists and new distance>best_eta. Parent[v]=u, i.e. next node from v toward pickup on original graph.
4. When queue empty or next valid distance>best_eta, return best; retain parent and winning taxi node when route requested. Positive weights mean no lower distance can be discovered after that condition.
5. Reconstruct route from selected taxi node following parent toward pickup; stop at pickup. Bound steps <=V, verify directed edges exist and accumulated shortest arc weights match eta; unreachable/loop is error. Return null if no taxi. For multiedges distance is per shortest valid edge; optionally store selected edge weight with parent. Route for pickup==node length 1, zero cost.

Compare assignment only with same outputs; optimized parent recording must be disabled for allocation-only mode if baseline doesn't record parents; use equivalent allocation-only methods. For route benchmark: all methods return reconstructed path by additional forward Dijkstra with parent or equivalent reverse parents; separately labeled end-to-end route timings. Different optimal paths are acceptable; cost and endpoints must match reference. Worst-case complexity O((V+E)log V), memory O(V+E). Early termination reduces explored K nodes and edges but does not improve asymptotic worst case; initialization d sized V remains O(V). Avoid false O(log V) claim.

### D — optional simulation (required after core, not benchmark prerequisite)

For a clearly separate synthetic occupancy mode, requests chronological, taxis at nodes available when busy_until <= arrival. For each event, build snapshot, find nearest taxi, calculate passenger leg via forward Dijkstra, update chosen taxi node to destination and busy_until=arrival+pickup_eta+trip_eta. Unreachable trip -> reject, no state change. Use identical event stream for compare reference vs optimized, assert identical assignments, occupancy and completion. KPI mean simulated pickup ETA, served/unserved count, utilization defined over horizon; algorithm should not improve ETA vs identical exact assignments; runtime only. No real-world claims. No simultaneous race conditions required.

## 5. Benchmark protocol and outputs

CLI:
```bash
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build --config Release
ctest --test-dir build -C Release --output-on-failure
./build/taxi_dispatch benchmark --profile legacy --out outputs
./build/taxi_dispatch benchmark --profile scale --out outputs
./build/taxi_dispatch query --nodes 4 --roads tests/fixtures/roads.csv --taxis tests/fixtures/taxis.csv --pickup 3
./build/taxi_dispatch simulate --seed 42 --out outputs
```
Windows binary may be build/Release/taxi_dispatch.exe (multi-config generator) or build/taxi_dispatch.exe (single); README exact commands for both. --help, --version. Unknown flag exits 2; invalid data exits nonzero with message. No inputs written outside selected output.

Benchmark implement steady_clock with milliseconds double, warmup all algorithms, 5 or 9 measured batch trials (legacy 5). Rotate method order each trial via deterministic permutation, isolate from I/O, setup and reporting. Collect per-trial runtime including allocation vectors except graph/index generation (separately measure setup), and checksum of outputs consumed to prevent compiler dead-code elimination. All output writes after timer. Run same query set; assert every result equality before timing summary. Include median (exact sorted middle), min/max, optional p95 per-query separate mode with overhead warning, work counters from untimed instrumented pass (not perturbing main timing). Reduction = 100*(1 - median_early/median_full); speedup = median_full/median_early. Use complete full-Dijkstra as primary baseline not repeated-Dijkstra inflated speedup. Also measure sparse case, no taxis, distant taxi; do not show only best scenario. If median<=0 report null, repeat more queries. Report system/compiler and whether process shared CPU.

Required CSV:
- scenario.csv: scenario_id,seed,V,undirected_roads,directed_arcs,taxis,queries,repeats,mode,setup_ms.
- trial_timings.csv: scenario_id,trial,algorithm,order,batch_ms,checksum.
- results.csv: scenario_id,taxis,queries,repeat_median_ms,full_median_ms,early_median_ms,reduction_pct,speedup,matches,route_matches.
- search_work.csv: scenario_id,algorithm,settled_nodes,edges_relaxed,heap_pushes,heap_pops.
- assignments.csv: scenario_id,request_id,pickup,reference_taxi,reference_eta,optimized_taxi,optimized_eta,match (null empty).
- route_examples.csv: scenario_id,request_id,route_nodes_delimited,verified_cost,eta.
- Legacy archive keep its original nonstandard first metadata line; NEW results.csv one header only. Write manifest, report, evidence and optional self-contained HTML charts as static output (generated from CSV, not hand-written values).

## 6. Tests (all mandatory)

| Test | Expected |
|---|---|
| Four-node weighted graph | known route and lowest ID correct; cheaper two-hop beats expensive direct |
| Directed one-way | reverse search exact, naive forward-from-pickup differs (so assert true directed path) |
| Disconnected, no taxis, unavailable | null answer, no overflow, exits gracefully |
| Equal ETA | two different vertices tied, lower taxi ID wins even if popped second |
| Same node | multiple IDs, choose lowest available; pickup same node ETA=0 |
| Parallel edges | route verifier selects correct cost; no triangle assumption |
| Negative/zero/out-of-range weights | reject before algorithms |
| Oracle | 100 seeded tiny random graphs × pickups × taxi sets, all exact against Floyd-Warshall |
| Route | endpoints, every edge valid, cost equals shortest ETA, no loop; test all queries in tiny graph |
| Batch | identical references and checksums, output row counts correct, no performance assertion tied to hardware |
| Simulation | busy taxi excluded, same chronology, identical outcomes |
| Clean builds | Debug and Release CTest green, sanitizer run if supported |

## 7. Evidence and limitations

Targets: exact allocation agreement 100% on all tested queries; runtime reduction vs full Dijkstra >=35% is a non-blocking empirical goal. Historical up to 99.03% (103.077×) is from prior synthetic prototype and only valid in that specific setup. Recompute on target laptop; distinguish "up to" from median across configurations. CV bullet after tests: "Reduced median taxi allocation/ETA query runtime by [X]% ([S]×) against full Dijkstra on a simulated [V]-node, [E]-road network using early-terminating reverse Dijkstra and node-indexed taxis." "Verified [N/N] exact assignments and arrival times against independent reference implementations." Include static snapshots and benchmark hardware. Document Dijkstra proof, adjacency list vs matrix, priority queue, why MST incorrect, tie handling, directed reversal, complexity, benchmarking fairness. Existing source archive can be used as learning artifact, not proof of a new run. No claims of actual traffic, rider latency, production scale or Uber/Ola integration.


## Advanced synthetic milestone

See [architecture, tests and benchmark](ADVANCED_ROUTING.md).

OpenStreetMap demo: 139 nodes, 197 directed edges, 60/60 cross-algorithm route agreements. [Setup and limits](OSM_DEMO.md).
