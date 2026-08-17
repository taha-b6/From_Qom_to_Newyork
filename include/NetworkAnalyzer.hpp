#ifndef NETWORK_ANALYZER_HPP
#define NETWORK_ANALYZER_HPP

#include "Graph.hpp"
#include <vector>
#include <string>

class NetworkAnalyzer {
private:
    const Graph& graph;
    
    mutable int time;
    mutable std::vector<int> discovery;
    mutable std::vector<int> low;
    mutable std::vector<int> parent;
    mutable std::vector<bool> visited;
    
    void dfsArticulation(int u, std::vector<int>& articulationPoints) const;
    
    void dfsBridges(int u, std::vector<std::pair<int, int>>& bridges) const;

public:
    NetworkAnalyzer(const Graph& g);
    
    std::vector<int> shortestPathInDAG(int src, int dest, const Graph& dagGraph) const;
    
    std::vector<int> getArticulationPoints() const;
    
    std::vector<std::pair<int, int>> getBridges() const;
    
    std::string findClosestStation(const std::string& query, int maxDistance = 3) const;
    int levenshteinDistance(const std::string& s1, const std::string& s2) const;
};

#endif 