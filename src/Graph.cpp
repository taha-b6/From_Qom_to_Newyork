#include "../include/Graph.hpp"
#include <queue>
#include <algorithm>
#include <iostream>
#include <tuple>

const std::vector<std::pair<std::string, std::string>> STATION_DATA = {
    {"Terminal_Mosaferbari", "ايستگاه ترمینال مسافربری قم"},
    {"Ghaleye_Kamkar", "ايستگاه قلعه كامكار"},
    {"Meydan_Keshavarz", "ايستگاه میدان كشاورز"},
    {"Meydan_Motahari", "ايستگاه میدان مطهرى"},
    {"Bimarestan_Nekouei", "ايستگاه بیمارستان نكويی"},
    {"Meydan_Baghiyatollah", "ايستگاه میدان بقیه الل"},
    {"Masjed_Moghaddas_Jamkaran", "ايستگاه مسجد مقدس جمكران"},
    {"Haram_Motahar_Hazrat_Masoumeh", "ايستگاه حرم مطهر حضرت معصومه (س)"},
    {"Salarieh", "ايستگاه سالاريه"},
    {"Darvazeh_Rey", "ايستگاه دروازه رى"},
    {"Bajak", "ايستگاه باجک"},
    {"Nirogah", "ايستگاه نیروگاه"},
    {"Sadeghieh", "ايستگاه صادقیه"},
    {"Chehel_Derakht", "ايستگاه چهل درخت"},
    {"Amin_Abad", "ايستگاه امین آباد"},
    {"Pardisan", "ايستگاه پرديسان"},
    {"Daneshghah_Qom", "ايستگاه دانشگاه قم"},
    {"Boustan_Janghali_Ghadir", "ايستگاه بوستان جنگلى غدير"},
    {"Boustan_Fadak", "ايستگاه بوستان فدک"},
    {"Rah_Ahan","ایستگاه راه آهن قم"}
};

const std::vector<std::tuple<int, int, double, double>> EDGE_DATA = {
    {0, 1, 1.2, 3},  
    {1, 2, 2.5, 5}, 
    {2, 3, 6, 10}, 
    {3, 4, 3, 5},  
    {4, 5, 2, 4},  
    {5, 6, 3.8, 6},  
    {3, 7, 1.5, 4}, 
    {7, 8, 1, 3},  
    {7, 9, 1.8, 4},  
    {9, 10, 1.3, 3}, 
    {3, 11, 2.8, 5}, 
    {11, 12, 1.5, 3},
    {12, 13, 1.7, 3}, 
    {13, 14, 1.4, 3}, 
    {11, 14, 2, 4},
    {5, 15, 5, 8},  
    {15, 16, 2.2, 4}, 
    {15, 17, 3.5, 6}, 
    {7, 18, 2.4, 4}, 
    {1, 19, 3, 5}, 
    {16, 6, 4.5, 7}   
};

Graph::Graph(int nodes) {
    numNodes = nodes;
    adjList.resize(numNodes);
}

Graph::Graph() {
    numNodes = STATION_DATA.size();
    adjList.resize(numNodes);
    
    for (int i = 0; i < numNodes; i++) {
        stations.push_back(Station(i, STATION_DATA[i].first, STATION_DATA[i].second));
        nameToId[STATION_DATA[i].first] = i;
        idToName[i] = STATION_DATA[i].first;
    }
    
    for (const auto& edge : EDGE_DATA) {
        int src = std::get<0>(edge);
        int dest = std::get<1>(edge);
        double dist = std::get<2>(edge);
        double time = std::get<3>(edge);
        
        if (src >= 0 && src < numNodes && dest >= 0 && dest < numNodes) {
            adjList[src].push_back(Neighbor(dest, dist, time));
            adjList[dest].push_back(Neighbor(src, dist, time));
        } 
        else {
            std::cerr << "Warning: Invalid edge (" << src << " -> " << dest << ") skipped. Node out of range." << std::endl;
        }
    }
}

int Graph::getNumNodes() const { 
    return numNodes; 
}

const std::vector<Neighbor>& Graph::getAdjList(int node) const {
    if (node < 0 || node >= numNodes) {
        static std::vector<Neighbor> empty;
        std::cerr << "Error: getAdjList called with invalid node " << node << std::endl;
        return empty;
    }
    return adjList[node];
}

const std::vector<Station>& Graph::getStations() const {
    return stations;
}

int Graph::getStationId(const std::string& name) const {
    auto it = nameToId.find(name);
    if (it != nameToId.end()) {
        return it->second;
    }
    return -1;
}

std::string Graph::getStationName(int id) const {
    auto it = idToName.find(id);
    if (it != idToName.end()) {
        return it->second;
    }
    return "";
}

bool Graph::hasStation(const std::string& name) const {
    return nameToId.find(name) != nameToId.end();
}

void Graph::addEdge(int u, int v, double dist, double time, bool bidirectional) {
    if (u >= 0 && u < numNodes && v >= 0 && v < numNodes) {
        adjList[u].push_back(Neighbor(v, dist, time));
        if (bidirectional) {
            adjList[v].push_back(Neighbor(u, dist, time));
        }
    }
}

bool Graph::isReachable(int src, int dest) const {
    if (src == dest) {
        return true;
    }
    if (src < 0 || src >= numNodes || dest < 0 || dest >= numNodes) {
        return false;
    }
    
    std::vector<bool> visited(numNodes, false);
    std::queue<int> q;
    
    visited[src] = true;
    q.push(src);
    
    while (!q.empty()) {
        int current = q.front();
        q.pop();
        
        for (const auto& neighbor : adjList[current]) {
            if (!visited[neighbor.to]) {
                if (neighbor.to == dest) {
                    return true;
                }
                visited[neighbor.to] = true;
                q.push(neighbor.to);
            }
        }
    }
    return false;
}

std::vector<int> Graph::findPath(int src, int dest) const {
    std::vector<int> path;
    if (src < 0 || src >= numNodes || dest < 0 || dest >= numNodes) {
        return path;
    }
    
    if (src == dest) {
        path.push_back(src);
        return path;
    }
    
    std::vector<bool> visited(numNodes, false);
    std::vector<int> parent(numNodes, -1);
    std::queue<int> q;
    
    visited[src] = true;
    q.push(src);
    
    while (!q.empty()) {
        int current = q.front();
        q.pop();
        
        if (current == dest) {
            break;
        }
        
        for (const auto& neighbor : adjList[current]) {
            if (!visited[neighbor.to]) {
                visited[neighbor.to] = true;
                parent[neighbor.to] = current;
                q.push(neighbor.to);
            }
        }
    }
    
    if (parent[dest] == -1 && src != dest) {
        return path;
    }
    
    for (int v = dest; v != -1; v = parent[v]) {
        path.push_back(v);
        if (v == src) break;
    }
    std::reverse(path.begin(), path.end());
    return path;
}

Graph Graph::buildExpressGraph(const std::vector<std::pair<int, int>>& expressEdges) const {
    Graph expressGraph(numNodes);
    expressGraph.stations = this->stations;
    expressGraph.nameToId = this->nameToId;
    expressGraph.idToName = this->idToName;

    for (const auto& edge : expressEdges) {
        int u = edge.first;
        int v = edge.second;
        
        double dist = 0.0, time = 0.0;
        for (const auto& neighbor : adjList[u]) {
            if (neighbor.to == v) {
                dist = neighbor.distance;
                time = neighbor.travelTime;
                break;
            }
        }
        expressGraph.addEdge(u, v, dist, time, false); 
    }

    return expressGraph;
}

void Graph::dfsBridgeAndAP(int u, std::vector<bool>& visited, std::vector<int>& disc, std::vector<int>& low, std::vector<int>& parent, std::vector<bool>& isAP, std::vector<std::pair<int, int>>& bridges, int& time) const {
    int children = 0;
    visited[u] = true;
    disc[u] = low[u] = ++time;

    for (const auto& neighbor : adjList[u]) {
        int v = neighbor.to;

        if (!visited[v]) {
            children++;
            parent[v] = u;
            dfsBridgeAndAP(v, visited, disc, low, parent, isAP, bridges, time);

            low[u] = std::min(low[u], low[v]);

            if (parent[u] != -1 && low[v] >= disc[u]) {
                isAP[u] = true;
            }

            if (low[v] > disc[u]) {
                bridges.push_back({u, v});
            }
        } 
        else if (v != parent[u]) {
            low[u] = std::min(low[u], disc[v]);
        }
    }

    if (parent[u] == -1 && children > 1) {
        isAP[u] = true;
    }
}

std::vector<int> Graph::findArticulationPoints() const {
    std::vector<bool> visited(numNodes, false);
    std::vector<int> disc(numNodes, 0);
    std::vector<int> low(numNodes, 0);
    std::vector<int> parent(numNodes, -1);
    std::vector<bool> isAP(numNodes, false);
    std::vector<std::pair<int, int>> bridges;
    int time = 0;

    for (int i = 0; i < numNodes; i++) {
        if (!visited[i]) {
            dfsBridgeAndAP(i, visited, disc, low, parent, isAP, bridges, time);
        }
    }

    std::vector<int> result;
    for (int i = 0; i < numNodes; i++) {
        if (isAP[i]) {
            result.push_back(i);
        }
    }
    return result;
}

std::vector<std::pair<int, int>> Graph::findBridges() const {
    std::vector<bool> visited(numNodes, false);
    std::vector<int> disc(numNodes, 0);
    std::vector<int> low(numNodes, 0);
    std::vector<int> parent(numNodes, -1);
    std::vector<bool> isAP(numNodes, false);
    std::vector<std::pair<int, int>> bridges;
    int time = 0;

    for (int i = 0; i < numNodes; i++) {
        if (!visited[i]) {
            dfsBridgeAndAP(i, visited, disc, low, parent, isAP, bridges, time);
        }
    }

    return bridges;
}

void Graph::printGraph() const {

    const std::string RESET       = "\033[0m";
    const std::string GRAY        = "\033[90m";
    const std::string YELLOW      = "\033[93m";
    const std::string CYAN        = "\033[96m";
    const std::string LIGHT_GREEN = "\033[92m";

    std::cout << "\n" << GRAY << "========================================================" << RESET << std::endl;
    std::cout << CYAN << "           QOM METRO NETWORK GRAPH TOPOLOGY             " << RESET << std::endl;
    std::cout << "           Total Stations: " << YELLOW << numNodes << RESET << std::endl;
    std::cout << GRAY << "========================================================\n" << RESET << std::endl;

    for (int i = 0; i < numNodes; i++) {

        std::cout << GRAY << "[" << YELLOW << i << GRAY << "] " << LIGHT_GREEN << stations[i].persianName << " " << GRAY << "(" << CYAN << stations[i].name << GRAY << ")" << RESET << std::endl;
        
        if (adjList[i].empty()) {
            std::cout << GRAY << "    └── (No Direct Connections)\n" << RESET;
        } 
        else {
            size_t total = adjList[i].size();
            for (size_t j = 0; j < total; j++) {
                const auto& neighbor = adjList[i][j];
                bool isLast = (j == total - 1);
                
                std::string branch = isLast ? "    └── " : "    ├── ";
                
                std::cout << GRAY << branch << "To [" << YELLOW << neighbor.to << GRAY << "] "
                          << LIGHT_GREEN << stations[neighbor.to].persianName << " "
                          << GRAY << "(" << CYAN << stations[neighbor.to].name << GRAY << ")"
                          << "  |  Dist: " << YELLOW << neighbor.distance << RESET << " km"
                          << GRAY << "  |  Time: " << YELLOW << neighbor.travelTime << RESET << " min"
                          << std::endl;
            }
        }
        std::cout << GRAY << "--------------------------------------------------------" << RESET << std::endl;
    }
}

void Graph::printStationInfo(int id) const {
    if (id >= 0 && id < numNodes) {
        std::cout << "Station " << id << ": " << stations[id].persianName << " (" << stations[id].name << ")" << std::endl;
    } 
    else {
        std::cout << "Invalid station ID: " << id << std::endl;
    }
}