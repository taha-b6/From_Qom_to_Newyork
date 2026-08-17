#ifndef NETWORK_ALGORITHMS_HPP
#define NETWORK_ALGORITHMS_HPP

#include "Graph.hpp"
#include <vector>
#include <iostream>


struct Edge {
    int src;      
    int dest;     
    double weight; 

    Edge(int s = 0, int d = 0, double w = 0.0) : src(s), dest(d), weight(w) {}

    bool operator<(const Edge& other) const {
        return weight < other.weight;
    }
};

struct DisjointSet {
    std::vector<int> parent;
    std::vector<int> rank;

    DisjointSet(int n) {
        parent.resize(n);
        rank.resize(n, 0);
        for (int i = 0; i < n; i++) {
            parent[i] = i;
        }
    }

    int find(int i) {
        if (parent[i] == i){
            return i;
        }
        return parent[i] = find(parent[i]);
    }

    bool unite(int i, int j) {
        int root_i = find(i);
        int root_j = find(j);
        if (root_i != root_j) {
            if (rank[root_i] < rank[root_j]) {
                std::swap(root_i, root_j);
            }
            parent[root_j] = root_i;
            if (rank[root_i] == rank[root_j]) {
                rank[root_i]++;
            }
            return true; 
        }
        return false;
    }
};

class NetworkAlgorithms {
public:
    NetworkAlgorithms() = default;

    std::vector<int> dijkstra(const Graph& graph, int src, std::vector<int>& parent, OptimizationCriterion criterion = OptimizationCriterion::DISTANCE);

    std::vector<Edge> kruskalMST(const Graph& graph, int& totalWeight);

    bool bellmanFord(const Graph& graph, int src, std::vector<double>& dist);

    std::vector<std::vector<double>> floydWarshall(const Graph& graph, OptimizationCriterion criterion = OptimizationCriterion::DISTANCE);

    double maxFlow(const Graph& graph, int source, int sink);
};

#endif 