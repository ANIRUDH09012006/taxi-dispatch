#include "dispatch.hpp"
#include <chrono>
#include <iostream>
#include <random>
#include <vector>
using namespace dispatch;
int main() {
    constexpr int n=2500, m=4900, q=180, fleet=250;
    Graph g(n); std::mt19937 rng(42); std::uniform_int_distribution<int> node(0,n-1), weight(1,120);
    for(int i=0;i<m;++i) g.add_directed(node(rng),node(rng),weight(rng));
    std::vector<Taxi> taxis; for(int i=0;i<fleet;++i) taxis.push_back({i,node(rng),true});
    std::vector<NodeId> pickups; for(int i=0;i<q;++i) pickups.push_back(node(rng));
    auto time=[&](auto fn){auto s=std::chrono::steady_clock::now(); for(auto p:pickups) fn(p); return std::chrono::duration<double,std::milli>(std::chrono::steady_clock::now()-s).count();};
    double repeated=time([&](NodeId p){(void)assign_repeated(g,taxis,p);});
    double full=time([&](NodeId p){(void)assign_full(g,taxis,p);});
    int mismatches=0;
    for(int i=0;i<q;++i) {
        auto a=assign_repeated(g,taxis,pickups[i]); auto b=assign_full(g,taxis,pickups[i]);
        if(a.taxi_id!=b.taxi_id || a.eta_s!=b.eta_s) { ++mismatches; std::cout<<"mismatch_query,"<<i<<"\n"; }
    }
    std::cout<<"nodes,"<<n<<"\nedges,"<<m<<"\nqueries,"<<q<<"\nfleet,"<<fleet<<"\nrepeated_ms,"<<repeated<<"\nfull_ms,"<<full<<"\nspeedup,"<<(full?repeated/full:0)<<"\nmismatches,"<<mismatches<<"\ncorrectness_pct,"<<(100.0*(q-mismatches)/q)<<"\n";
}
