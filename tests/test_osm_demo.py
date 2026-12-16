"""Usage: python tests/test_osm_demo.py /tmp/dispatch-route"""
import pathlib
import sys
import tempfile
import xml.etree.ElementTree as ET
sys.path.insert(0,str(pathlib.Path(__file__).resolve().parents[1]/"tools"))
from osm_demo import graph,run

root=ET.fromstring("""<osm><node id="1" lat="28.55" lon="77.19"/>
<node id="2" lat="28.55" lon="77.1902"/><node id="3" lat="28.55" lon="77.1904"/>
<way><nd ref="1"/><nd ref="2"/><nd ref="3"/>
<tag k="highway" v="residential"/><tag k="oneway" v="yes"/></way></osm>""")
coordinates,edges=graph(root)
assert len(coordinates)==3
assert {(u,v) for u,v,w in edges}=={(0,1),(1,2)}
with tempfile.TemporaryDirectory() as d:
    out=pathlib.Path(d)/"route.html"
    r=run(root,sys.argv[1],20,out)
    assert r["matching_algorithms"]==20 and 0<r["reachable"]<20
    doc=out.read_text()
    assert "OpenStreetMap contributors" in doc and "q.onchange=show" in doc
print("OSM adapter, JSON paths and HTML generation tests passed")
