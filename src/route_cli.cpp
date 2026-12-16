#include "advanced.hpp"
#include <iostream>
#include <string>
int main(){
 using namespace dispatch;
 try{
  int n,m;if(!(std::cin>>n>>m)||n<1||n>1000000||m<0||m>5000000)throw std::invalid_argument("invalid graph size");
  std::vector<Point> p(n);for(auto& x:p)if(!(std::cin>>x.x>>x.y))throw std::invalid_argument("invalid point");
  Graph g(n);for(int i=0;i<m;++i){NodeId u,v;Seconds w;if(!(std::cin>>u>>v>>w)||w>=INF)throw std::invalid_argument("invalid edge");g.add_directed(u,v,w);}
  Router r(g,std::move(p));int q;if(!(std::cin>>q)||q<0||q>10000)throw std::invalid_argument("invalid query count");
  for(int i=0;i<q;++i){NodeId u,v;if(!(std::cin>>u>>v))throw std::invalid_argument("invalid route query");
   auto [a,path]=r.path(u,v);auto b=r.shortest(u,v,true),c=r.bidirectional(u,v);
   if(a!=b||a!=c)throw std::runtime_error("routing disagreement");
   std::cout<<"{\"from\":"<<u<<",\"to\":"<<v<<",\"eta_s\":";
   if(a==INF)std::cout<<"null";else std::cout<<a;
   std::cout<<",\"path\":[";for(size_t j=0;j<path.size();++j)std::cout<<(j?",":"")<<path[j];std::cout<<"]}\n";
  }
 }catch(const std::exception& e){std::cerr<<e.what()<<'\n';return 1;}
}
