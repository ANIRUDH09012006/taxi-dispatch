"""Run a deterministic route demo from a local OSM XML extract. No network calls."""
import argparse
import json
import math
import random
import subprocess
import xml.etree.ElementTree as ET

ROADS = {"motorway", "trunk", "primary", "secondary", "tertiary", "unclassified",
         "residential", "living_street", "service", "motorway_link", "trunk_link",
         "primary_link", "secondary_link", "tertiary_link"}

def graph(root):
    nodes = {n.attrib["id"]: (float(n.attrib["lat"]), float(n.attrib["lon"]))
             for n in root.findall("node")}
    selected, edges = {}, []
    for way in root.findall("way"):
        tags = {e.attrib["k"]: e.attrib["v"] for e in way.findall("tag")}
        if tags.get("highway") not in ROADS or tags.get("access") in {"no", "private"}:
            continue
        nd = [e.attrib["ref"] for e in way.findall("nd")]
        one = tags.get("oneway", "yes" if tags.get("junction") == "roundabout"
                       or tags["highway"] == "motorway" else "no")
        for u, v in zip(nd, nd[1:]):
            if u not in nodes or v not in nodes or u == v:
                continue
            for k in (u, v):
                selected.setdefault(k, len(selected))
            lat1, lon1 = nodes[u]
            lat2, lon2 = nodes[v]
            length = 111_200 * math.hypot(lat1-lat2, (lon1-lon2)*math.cos(math.radians((lat1+lat2)/2)))
            seconds = max(1, math.ceil(length / (30_000 / 3600)))
            if one != "-1":
                edges.append((selected[u], selected[v], seconds))
            if one not in {"yes", "true", "1"}:
                edges.append((selected[v], selected[u], seconds))
    coords = [(round(nodes[k][1]*10000), round(nodes[k][0]*10000)) for k in selected]
    return coords, edges

def run(root, engine, count, html=None):
    coords, edges = graph(root)
    if len(coords) < 2:
        raise ValueError("expected at least two routable nodes")
    rng = random.Random(42)
    queries = [tuple(rng.sample(range(len(coords)), 2)) for _ in range(count)]
    lines = [(len(coords), len(edges)), *coords, *edges, (len(queries),), *queries]
    result = subprocess.run([engine], input="\n".join(" ".join(map(str, x)) for x in lines)+"\n",
                            text=True, capture_output=True, check=True)
    routes = [json.loads(line) for line in result.stdout.splitlines()]
    if len(routes) != count:
        raise ValueError("incomplete route response")
    for row,(u,v) in zip(routes,queries):
        path = row["path"]
        if row["from"] != u or row["to"] != v or (bool(path)!=(row["eta_s"] is not None)):
            raise ValueError("route endpoint or reachability mismatch")
        if path and (path[0]!=u or path[-1]!=v):
            raise ValueError("path does not connect requested points")
    weights={}
    for u,v,w in edges:
        key=(u,v)
        weights[key]=min(w,weights.get(key,w))
    for row in routes:
        if row["path"] and sum(weights[x] for x in zip(row["path"], row["path"][1:]))!=row["eta_s"]:
            raise ValueError("path cost differs from ETA")
    if html:
        from pathlib import Path
        x0,y0=min(x for x,y in coords),min(y for x,y in coords)
        sx,sy=max(1,max(x for x,y in coords)-x0),max(1,max(y for x,y in coords)-y0)
        def point(i):
            x,y=coords[i]
            return f"{10+780*(x-x0)/sx:.1f},{510-500*(y-y0)/sy:.1f}"
        roads="".join(f'<polyline points="{point(u)} {point(v)}"/>' for u,v,w in edges)
        paths=[" ".join(map(point,r["path"])) for r in routes]
        options="".join(f'<option value="{idx}">{row["from"]} to {row["to"]}: {row["eta_s"] if row["eta_s"] is not None else "unreachable"}</option>' for idx,row in enumerate(routes))
        doc=(f'<!doctype html><meta charset="utf-8"><title>Taxi route explorer</title><h1>Taxi route explorer</h1><label>Route <select id="q">{options}</select></label>'
             f'<svg viewBox="0 0 800 520" width="100%"><g fill="none" stroke="#b0bac5">{roads}</g><polyline id="selected" fill="none" stroke="#d12424" stroke-width="5"/></svg>'
             '<p><a href="https://www.openstreetmap.org/copyright">© OpenStreetMap contributors, ODbL</a>. ETAs assume 30 km/h.</p>'
             f'<script>const paths={json.dumps(paths)}; const q=document.getElementById("q"), selected=document.getElementById("selected"); function show(){{selected.setAttribute("points",paths[q.value]||"");}} q.onchange=show; show();</script>')
        Path(html).write_text(doc,encoding="utf-8")
    return {"nodes":len(coords), "directed_edges":len(edges), "queries":count,
            "reachable":sum(x["eta_s"] is not None for x in routes), "matching_algorithms":len(routes),
            "attribution":"© OpenStreetMap contributors, ODbL https://www.openstreetmap.org/copyright",
            "assumed_speed_kmh":30}

if __name__ == "__main__":
    p=argparse.ArgumentParser(description=__doc__)
    p.add_argument("extract")
    p.add_argument("engine")
    p.add_argument("--count",type=int,default=60)
    p.add_argument("--html")
    a=p.parse_args()
    print(json.dumps(run(ET.parse(a.extract).getroot(),a.engine,a.count,a.html),indent=2))
