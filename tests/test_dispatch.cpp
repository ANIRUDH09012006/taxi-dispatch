#include "dispatch.hpp"
#include <iostream>
using namespace dispatch;
int main(){Graph g(5);g.add_directed(1,0,3);g.add_directed(2,1,4);g.add_directed(0,2,10);g.add_directed(3,4,1);auto d=dijkstra(g,0);if(d[2]!=10||d[4]!=INF)return 1;std::vector<Taxi>t{{9,2,true},{3,1,true},{1,4,true}};auto a=assign_full(g,t,0);if(!a.taxi_id||*a.taxi_id!=3||!*a.eta_s||*a.eta_s!=3)return 2;auto b=assign_repeated(g,t,0);if(a.taxi_id!=b.taxi_id||a.eta_s!=b.eta_s)return 3;std::cout<<"dispatch tests passed\n";}
