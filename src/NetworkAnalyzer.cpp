#include "../include/NetworkAnalyzer.hpp"
#include <algorithm>
#include <queue>
#include <climits>
#include <cmath>

NetworkAnalyzer::NetworkAnalyzer(const Graph& g) : graph(g) {
    time = 0;
}

std::vector<int> NetworkAnalyzer::shortestPathInDAG(int src, int dest, const Graph& dagGraph) const {
    int n = dagGraph.getNumNodes();
    std::vector<int> dist(n, INT_MAX);
    std::vector<int> parentNode(n, -1);
    
    std::vector<int> inDegree(n, 0);
    for (int u = 0; u < n; u++) {
        for (const auto& neighbor : dagGraph.getAdjList(u)) {
            inDegree[neighbor.to]++;
        }
    }

    std::queue<int> q;
    for (int i = 0; i < n; i++) {
        if (inDegree[i] == 0) {
            q.push(i);
        }
    }

    std::vector<int> topoOrder;
    while (!q.empty()) {
        int u = q.front();
        q.pop();
        topoOrder.push_back(u);

        for (const auto& neighbor : dagGraph.getAdjList(u)) {
            if (--inDegree[neighbor.to] == 0) {
                q.push(neighbor.to);
            }
        }
    }

    dist[src] = 0;
    for (int u : topoOrder) {
        if (dist[u] != INT_MAX) {
            for (const auto& neighbor : dagGraph.getAdjList(u)) {
                int v = neighbor.to;
                int weight = neighbor.distance;
                if (dist[u] + weight < dist[v]) {
                    dist[v] = dist[u] + weight;
                    parentNode[v] = u;
                }
            }
        }
    }

    std::vector<int> path;
    if (dist[dest] == INT_MAX) {
        return path;
    }

    for (int curr = dest; curr != -1; curr = parentNode[curr]) {
        path.push_back(curr);
    }
    std::reverse(path.begin(), path.end());
    return path;
}

void NetworkAnalyzer::dfsArticulation(int u, std::vector<int>& articulationPoints) const {
    int children = 0;
    visited[u] = true;
    discovery[u] = low[u] = ++time;

    for (const auto& neighbor : graph.getAdjList(u)) {
        int v = neighbor.to;

        if (!visited[v]) {
            children++;
            parent[v] = u;
            dfsArticulation(v, articulationPoints);

            low[u] = std::min(low[u], low[v]);

            if (parent[u] != -1 && low[v] >= discovery[u]) {
                if (std::find(articulationPoints.begin(), articulationPoints.end(), u) == articulationPoints.end()) {
                    articulationPoints.push_back(u);
                }
            }
        } 
        else if (v != parent[u]) {
            low[u] = std::min(low[u], discovery[v]);
        }
    }

    if (parent[u] == -1 && children > 1) {
        if (std::find(articulationPoints.begin(), articulationPoints.end(), u) == articulationPoints.end()) {
            articulationPoints.push_back(u);
        }
    }
}

std::vector<int> NetworkAnalyzer::getArticulationPoints() const {
    std::vector<int> result;
    int n = graph.getNumNodes();
    
    discovery.assign(n, -1);
    low.assign(n, -1);
    parent.assign(n, -1);
    visited.assign(n, false);
    time = 0;
    
    for (int i = 0; i < n; i++) {
        if (!visited[i]) {
            dfsArticulation(i, result);
        }
    }
    
    return result;
}

void NetworkAnalyzer::dfsBridges(int u, std::vector<std::pair<int, int>>& bridges) const {
    visited[u] = true;
    discovery[u] = low[u] = ++time;

    for (const auto& neighbor : graph.getAdjList(u)) {
        int v = neighbor.to;

        if (!visited[v]) {
            parent[v] = u;
            dfsBridges(v, bridges);

            low[u] = std::min(low[u], low[v]);

            if (low[v] > discovery[u]) {
                bridges.push_back({u, v});
            }
        } 
        else if (v != parent[u]) {
            low[u] = std::min(low[u], discovery[v]);
        }
    }
}

std::vector<std::pair<int, int>> NetworkAnalyzer::getBridges() const {
    std::vector<std::pair<int, int>> result;
    int n = graph.getNumNodes();
    
    discovery.assign(n, -1);
    low.assign(n, -1);
    parent.assign(n, -1);
    visited.assign(n, false);
    time = 0;
    
    for (int i = 0; i < n; i++) {
        if (!visited[i]) {
            dfsBridges(i, result);
        }
    }
    
    return result;
}

int NetworkAnalyzer::levenshteinDistance(const std::string& s1, const std::string& s2) const {
    auto utf8_to_utf32 = [](const std::string& str) {
        std::u32string u32str;
        size_t i = 0;
        while (i < str.length()) {
            unsigned char c = str[i];
            char32_t code_point = 0;
            size_t bytes = 1;

            if ((c & 0x80) == 0) { 
                code_point = c; bytes = 1; 
            }
            else if ((c & 0xE0) == 0xC0) { 
                code_point = c & 0x1F; bytes = 2; 
            }
            else if ((c & 0xF0) == 0xE0) { 
                code_point = c & 0x0F; bytes = 3; 
            }
            else if ((c & 0xF8) == 0xF0) { 
                code_point = c & 0x07; bytes = 4; 
            }

            for (size_t j = 1; j < bytes && (i + j) < str.length(); ++j) {
                code_point = (code_point << 6) | (str[i + j] & 0x3F);
            }
            u32str.push_back(code_point);
            i += bytes;
        }
        return u32str;
    };

    std::u32string u1 = utf8_to_utf32(s1);
    std::u32string u2 = utf8_to_utf32(s2);

    int m = u1.length();
    int n = u2.length();

    std::vector<int> prev(n + 1), curr(n + 1);
    for (int j = 0; j <= n; j++) {
        prev[j] = j;
    }

    for (int i = 1; i <= m; i++) {
        curr[0] = i;
        for (int j = 1; j <= n; j++) {
            if (u1[i - 1] == u2[j - 1]) {
                curr[j] = prev[j - 1];
            } 
            else {
                curr[j] = 1 + std::min({prev[j], curr[j - 1], prev[j - 1]});
            }
        }
        prev = curr;
    }

    return prev[n];
}

std::string NetworkAnalyzer::findClosestStation(const std::string& query, int maxDistance) const {
    std::string bestMatch;
    int minDist = INT_MAX;
    
    for (const auto& station : graph.getStations()) {
        int dist = levenshteinDistance(query, station.name);
        if (dist < minDist && dist <= maxDistance) {
            minDist = dist;
            bestMatch = station.name;
        }
    }
    
    if (bestMatch.empty()) {
        for (const auto& station : graph.getStations()) {
            std::string persianName = station.persianName;
            
            if (persianName.rfind("ايستگاه ", 0) == 0) {
                persianName = persianName.substr(15); 
            } 
            else if (persianName.rfind("ایستگاه ", 0) == 0) {
                persianName = persianName.substr(15);
            }
            
            int dist = levenshteinDistance(query, persianName);
            if (dist < minDist && dist <= maxDistance) {
                minDist = dist;
                bestMatch = station.name;
            }
        }
    }
    
    return bestMatch;
}