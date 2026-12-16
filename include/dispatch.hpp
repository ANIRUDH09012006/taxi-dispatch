#pragma once
#include <cstdint>
#include <limits>
#include <optional>
#include <queue>
#include <vector>
namespace dispatch {
using NodeId=int32_t; using TaxiId=int32_t; using Seconds=int64_t;
constexpr Seconds INF=std::numeric_limits<Seconds>::max()/4;
struct Edge{NodeId to; Seconds weight;}; struct Taxi{TaxiId id; NodeId node; bool available;};
struct Assignment{std::optional<TaxiId> taxi_id; std::optional<Seconds> eta_s;};
class Graph { std::vector<std::vector<Edge>> a_; public: explicit Graph(size_t n):a_(n){}; size_t size()const{return a_.size();} void add_directed(NodeId u,NodeId v,Seconds w); Graph reversed()const; const auto& adjacent(NodeId u)const{return a_.at(u);} };
std::vector<Seconds> dijkstra(const Graph& g,NodeId source);
Assignment assign_repeated(const Graph& g,const std::vector<Taxi>& taxis,NodeId pickup);
Assignment assign_full(const Graph& g,const std::vector<Taxi>& taxis,NodeId pickup);
}
