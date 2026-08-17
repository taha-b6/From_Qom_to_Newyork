#ifndef GRAPH_HPP
#define GRAPH_HPP

#include <vector>
#include <string>
#include <unordered_map>
#include <utility>


struct Neighbor {
    int to;          
    double distance;  
    double travelTime; 
    
    Neighbor(int t, double dist, double time = 0.0) : to(t), distance(dist), travelTime(time) {}
};

struct Station {
    int id;
    std::string name;
    std::string persianName;
    
    Station(int i, const std::string& n, const std::string& p) : id(i), name(n), persianName(p) {}
};

enum class OptimizationCriterion {
    DISTANCE,
    TIME
};

class Graph {
private:
    int numNodes;
    std::vector<Station> stations;
    std::vector<std::vector<Neighbor>> adjList; 
    
    std::unordered_map<std::string, int> nameToId;
    std::unordered_map<int, std::string> idToName;

    void dfsBridgeAndAP(int u, std::vector<bool>& visited, std::vector<int>& disc, std::vector<int>& low, std::vector<int>& parent, std::vector<bool>& isAP, std::vector<std::pair<int, int>>& bridges, int& time) const;

public:

    Graph();
    
    explicit Graph(int nodes);

    int getNumNodes() const;
    const std::vector<Neighbor>& getAdjList(int node) const;
    const std::vector<Station>& getStations() const;
    
    int getStationId(const std::string& name) const;
    std::string getStationName(int id) const;
    bool hasStation(const std::string& name) const;

    void addEdge(int u, int v, double dist, double time, bool bidirectional = true);

    bool isReachable(int src, int dest) const;
    std::vector<int> findPath(int src, int dest) const;
    
    Graph buildExpressGraph(const std::vector<std::pair<int, int>>& expressEdges) const;
    
    std::vector<int> findArticulationPoints() const;
    std::vector<std::pair<int, int>> findBridges() const;
    
    void printGraph() const;
    void printStationInfo(int id) const;
};

#endif 