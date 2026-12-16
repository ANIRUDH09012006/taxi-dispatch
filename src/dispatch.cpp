#include "dispatch.hpp"
#include <stdexcept>
#include <functional>
#include <algorithm>
namespace dispatch {
void Graph::add_directed(NodeId u,NodeId v,Seconds w){ if(u<0||v<0||size_t(u)>=size()||size_t(v)>=size()||w<=0) throw std::invalid_argument("invalid edge"); a_[u].push_back({v,w}); }
Graph Graph::reversed()const{ Graph r(size()); for(NodeId u=0;u<static_cast<NodeId>(size());++u) for(auto e:a_[u]) r.add_directed(e.to,u,e.weight); return r; }
std::vector<Seconds> dijkstra(const Graph& g,NodeId source){
 if(source<0||size_t(source)>=g.size()) throw std::invalid_argument("invalid source");
 std::vector<Seconds>d(g.size(),INF); d[source]=0; using Q=std::pair<Seconds,NodeId>; std::priority_queue<Q,std::vector<Q>,std::greater<Q>>q; q.push({0,source});
 while(!q.empty()){auto [du,u]=q.top();q.pop();if(du!=d[u])continue;for(auto e:g.adjacent(u)){if(du>INF-e.weight)continue;if(du+e.weight<d[e.to]){d[e.to]=du+e.weight;q.push({d[e.to],e.to});}}} return d;
}
Assignment choose(const std::vector<std::pair<Seconds,TaxiId>>& c){if(c.empty())return{};auto best=*std::min_element(c.begin(),c.end(),[](auto&a,auto&b){return a.first!=b.first?a.first<b.first:a.second<b.second;});return {best.second,best.first};}
Assignment assign_repeated(const Graph&g,const std::vector<Taxi>&t,NodeId p){std::vector<std::pair<Seconds,TaxiId>>c;for(auto x:t)if(x.available){auto d=dijkstra(g,x.node);if(d[p]!=INF)c.push_back({d[p],x.id});}return choose(c);}
Assignment assign_full(const Graph&g,const std::vector<Taxi>&t,NodeId p){auto d=dijkstra(g.reversed(),p);std::vector<std::pair<Seconds,TaxiId>>c;for(auto x:t)if(x.available&&d[x.node]!=INF)c.push_back({d[x.node],x.id});return choose(c);}
}
