#include "advanced.hpp"
#include <chrono>
#include <iostream>
#include <random>
#include <stdexcept>
#include <string>
using namespace dispatch;
using Clock=std::chrono::steady_clock;
void check(bool x){if(!x)throw std::runtime_error("routing verification failed");}
template<class F> double timed(F fn){auto t=Clock::now();fn();return std::chrono::duration<double,std::milli>(Clock::now()-t).count();}
bool same(const Assignment&a,const Assignment&b){return a.taxi_id==b.taxi_id&&a.eta_s==b.eta_s;}
int main(int argc,char**){
 const bool bench=argc>1;
 const int side=bench?50:12,n=side*side,requests=bench?180:35,capacity=bench?250:40;
 std::cout<<"traffic,nodes,edges,taxis,requests,assignment_matches,point_checks,spatial_matches,naive_ms,full_cached_ms,early_ms,point_full_ms,point_early_ms,astar_ms,bidir_ms\n";
 for(int congestion:{1,3}){
  Graph g(n);std::vector<Point> pts;int edges=0;std::mt19937 rng(42);
  for(int i=0;i<n;++i){int x=i%side,y=i/side;pts.push_back({x,y});
   auto edge=[&](int j){g.add_directed(i,j,(5+rng()%4)*((x+y)%7==0?congestion:1));++edges;};
   if(x+1<side)edge(i+1);if(x>0)edge(i-1);if(y+1<side)edge(i+side);if(y>0)edge(i-side);
  }
  Graph rev=g.reversed();Router r(g,pts);std::vector<Taxi> base;for(int j=0;j<capacity;++j)base.push_back({j,static_cast<NodeId>(rng()%n),true});
  std::vector<NodeId> p;for(int j=0;j<requests;++j)p.push_back(rng()%n);
  auto fleet=[&](int k){auto t=base;for(auto& x:t)x.available=(x.id+k)%7!=0;return t;};
  std::vector<std::vector<Taxi>> fleets;for(int k=0;k<requests;++k)fleets.push_back(fleet(k));
  std::vector<Assignment>want(requests);
  double naive=timed([&]{for(int k=0;k<requests;++k)want[k]=assign_repeated(g,fleets[k],p[k]);});
  double cached=timed([&]{for(int k=0;k<requests;++k){auto d=dijkstra(rev,p[k]);Assignment best;
   for(auto t:fleets[k])if(t.available&&d[t.node]!=INF&&(!best.eta_s||std::make_pair(d[t.node],t.id)<std::make_pair(*best.eta_s,*best.taxi_id)))best={t.id,d[t.node]};
   check(same(best,want[k]));}});
  double early=timed([&]{for(int k=0;k<requests;++k)check(same(r.assign_early(fleets[k],p[k]),want[k]));});
  int indexed=0;
  for(int k=0;k<requests;++k){Point center=pts[p[k]],lo{center.x-3,center.y-3},hi{center.x+3,center.y+3};std::vector<TaxiId> oracle;
   for(auto t:fleets[k]){auto v=pts[t.node];if(t.available&&v.x>=lo.x&&v.x<=hi.x&&v.y>=lo.y&&v.y<=hi.y)oracle.push_back(t.id);}
   check(TaxiIndex(fleets[k],pts).box(lo,hi)==oracle);++indexed;
  }
  std::vector<Seconds>d(requests);double full=timed([&]{for(int k=0;k<requests;++k)d[k]=dijkstra(g,base[k%capacity].node)[p[k]];});
  auto measure=[&](auto method){return timed([&]{for(int k=0;k<requests;++k)check(method(base[k%capacity].node,p[k])==d[k]);});};
  double pt=measure([&](auto s,auto t){return r.shortest(s,t);}),as=measure([&](auto s,auto t){return r.shortest(s,t,true);}),bi=measure([&](auto s,auto t){return r.bidirectional(s,t);});
  std::cout<<congestion<<','<<n<<','<<edges<<','<<capacity<<','<<requests<<','<<requests<<','<<3*requests<<','<<indexed<<','<<naive<<','<<cached<<','<<early<<','<<full<<','<<pt<<','<<as<<','<<bi<<'\n';
 }
 Graph directed(5);directed.add_directed(0,1,4);directed.add_directed(1,2,5);directed.add_directed(3,2,5);
 Router r(directed,{{0,0},{1,0},{2,0},{2,1},{7,7}});
 for(int u=0;u<5;++u){auto ref=dijkstra(directed,u);for(int v=0;v<5;++v){check(r.shortest(u,v,true)==ref[v]);check(r.bidirectional(u,v)==ref[v]);}}
 check(r.assign_early({{2,1,true},{1,3,true},{0,4,true}},2).taxi_id==1);
 check(!r.assign_early({{1,1,false}},2).taxi_id);
}
