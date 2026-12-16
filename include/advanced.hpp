#pragma once
#include "dispatch.hpp"
#include <algorithm>
#include <cmath>
#include <map>
#include <stdexcept>
#include <tuple>
namespace dispatch {
struct Point { int x,y; };
using Queue=std::priority_queue<std::pair<Seconds,NodeId>,std::vector<std::pair<Seconds,NodeId>>,std::greater<>>;
inline Seconds add_cost(Seconds a,Seconds b){return a>=INF-b?INF:a+b;}
inline Seconds manhattan(Point a,Point b){return std::abs(Seconds(a.x)-b.x)+std::abs(Seconds(a.y)-b.y);}
class Router {
 const Graph g_,r_; const std::vector<Point> p_; Seconds scale_=INF;
 public:
 explicit Router(const Graph& g,std::vector<Point> p):g_(g),r_(g.reversed()),p_(std::move(p)){
  if(p_.size()!=g_.size()) throw std::invalid_argument("one coordinate per node required");
  for(NodeId u=0;u<(NodeId)g_.size();++u)for(auto e:g_.adjacent(u)){
   const auto l=manhattan(p_[u],p_[e.to]);if(l)scale_=std::min(scale_,e.weight/l);
  }
  if(scale_==INF)scale_=0;
 }
 Seconds shortest(NodeId s,NodeId t,bool heuristic=false)const{
  (void)p_.at(s);(void)p_.at(t);
  auto h=[&](NodeId u){auto l=manhattan(p_[u],p_[t]);return heuristic&&l&&scale_ ? (scale_>INF/l?INF:scale_*l):0;};
  std::vector<Seconds>d(g_.size(),INF);Queue q;d[s]=0;q.emplace(h(s),s);
  while(!q.empty()){auto [f,u]=q.top();q.pop();if(f!=add_cost(d[u],h(u)))continue;if(u==t)return d[u];
   for(auto e:g_.adjacent(u)){auto v=add_cost(d[u],e.weight);if(v<d[e.to]){d[e.to]=v;q.emplace(add_cost(v,h(e.to)),e.to);}}
  }return INF;
 }
 std::pair<Seconds,std::vector<NodeId>> path(NodeId s,NodeId t)const{
  (void)p_.at(s);(void)p_.at(t);
  std::vector<Seconds>d(g_.size(),INF);std::vector<NodeId> parent(g_.size(),-1);
  Queue q;d[s]=0;q.emplace(0,s);
  while(!q.empty()){auto [cost,u]=q.top();q.pop();if(cost!=d[u])continue;if(u==t){
   std::vector<NodeId> result;for(NodeId v=t;v!=-1;v=parent[v])result.push_back(v);
   std::reverse(result.begin(),result.end());return {cost,result};}
   for(auto e:g_.adjacent(u)){auto v=add_cost(cost,e.weight);if(v<d[e.to]){d[e.to]=v;parent[e.to]=u;q.emplace(v,e.to);}}
  }return {INF,{}};
 }
 Seconds bidirectional(NodeId s,NodeId t)const{
  (void)p_.at(s);(void)p_.at(t);if(s==t)return 0;
  std::vector<Seconds>d[2]={std::vector<Seconds>(g_.size(),INF),std::vector<Seconds>(g_.size(),INF)};
  Queue q[2];d[0][s]=d[1][t]=0;q[0].emplace(0,s);q[1].emplace(0,t);Seconds best=INF;
  for(;;){
   for(int i=0;i<2;++i)while(!q[i].empty()&&q[i].top().first!=d[i][q[i].top().second])q[i].pop();
   if(q[0].empty()||q[1].empty()||add_cost(q[0].top().first,q[1].top().first)>=best)break;
   int i=q[1].top().first<q[0].top().first;auto [cost,u]=q[i].top();q[i].pop();
   best=std::min(best,add_cost(cost,d[1-i][u]));
   for(auto e:(i?r_:g_).adjacent(u)){auto v=add_cost(cost,e.weight);if(v<d[i][e.to]){
     d[i][e.to]=v;q[i].emplace(v,e.to);best=std::min(best,add_cost(v,d[1-i][e.to]));}}
  }return best;
 }
 Assignment assign_early(const std::vector<Taxi>& taxis,NodeId pickup)const{
  (void)p_.at(pickup);std::map<NodeId,TaxiId> available;
  for(auto t:taxis)if(t.available){(void)p_.at(t.node);auto [it,ok]=available.emplace(t.node,t.id);if(!ok)it->second=std::min(it->second,t.id);}
  if(available.empty())return {};
  std::vector<Seconds>d(g_.size(),INF);Queue q;d[pickup]=0;q.emplace(0,pickup);Assignment result;
  while(!q.empty()){auto [cost,u]=q.top();q.pop();if(cost!=d[u])continue;if(result.eta_s&&cost>*result.eta_s)break;
   auto it=available.find(u);if(it!=available.end()&&(!result.taxi_id||it->second<*result.taxi_id))result={it->second,cost};
   for(auto e:r_.adjacent(u)){auto v=add_cost(cost,e.weight);if(v<d[e.to]){d[e.to]=v;q.emplace(v,e.to);}}
  }return result;
 }
};
class TaxiIndex {
 std::map<int,std::multimap<int,TaxiId>> by_x_;
 public:
 TaxiIndex(const std::vector<Taxi>& taxis,const std::vector<Point>& coords){
  for(auto t:taxis)if(t.available){auto p=coords.at(t.node);by_x_[p.x].emplace(p.y,t.id);}
 }
 std::vector<TaxiId> box(Point min,Point max)const{
  if(min.x>max.x||min.y>max.y)throw std::invalid_argument("inverted box");
  std::vector<TaxiId> out;
  for(auto x=by_x_.lower_bound(min.x);x!=by_x_.end()&&x->first<=max.x;++x)
   for(auto y=x->second.lower_bound(min.y);y!=x->second.end()&&y->first<=max.y;++y)out.push_back(y->second);
  std::sort(out.begin(),out.end());return out;
 }
};
}
