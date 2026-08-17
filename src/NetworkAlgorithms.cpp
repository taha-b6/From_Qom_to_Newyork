#include "../include/NetworkAlgorithms.hpp"
#include <queue>
#include <algorithm>
#include <limits>

std::vector<int> NetworkAlgorithms::dijkstra(const Graph& graph, int src, std::vector<int>& parent, OptimizationCriterion criterion) {
    int numNodes = graph.getNumNodes();
    
    std::vector<int> dist(numNodes, 1000000000);
    parent.assign(numNodes, -1);

    std::priority_queue<std::pair<int, int>, std::vector<std::pair<int, int>>, std::greater<std::pair<int, int>>> pq;

    dist[src] = 0;
    pq.push({0, src});

    while (!pq.empty()) {
        int currentDist = pq.top().first;
        int u = pq.top().second;
        pq.pop();

        if (currentDist > dist[u]) continue;

        for (const auto& neighbor : graph.getAdjList(u)) {
            int v = neighbor.to;
            int weight = (criterion == OptimizationCriterion::TIME) ? neighbor.travelTime : neighbor.distance;

            if (dist[u] + weight < dist[v]) {
                dist[v] = dist[u] + weight;
                parent[v] = u;
                pq.push({dist[v], v});
            }
        }
    }
    return dist;
}

std::vector<Edge> NetworkAlgorithms::kruskalMST(const Graph& graph, int& totalWeight) {
    int numNodes = graph.getNumNodes();
    std::vector<Edge> allEdges;
    totalWeight = 0;

    for (int u = 0; u < numNodes; u++) {
        for (const auto& neighbor : graph.getAdjList(u)) {
            if (u < neighbor.to) {
                allEdges.push_back(Edge(u, neighbor.to, neighbor.distance));
            }
        }
    }

    std::sort(allEdges.begin(), allEdges.end());

    DisjointSet dsu(numNodes);
    std::vector<Edge> mstResult;

    for (const auto& edge : allEdges) {
        if (dsu.unite(edge.src, edge.dest)) {
            mstResult.push_back(edge);
            totalWeight += edge.weight;
            
            if (mstResult.size() == static_cast<size_t>(numNodes - 1)) {
                break;
            }
        }
    }
    return mstResult;
}

bool NetworkAlgorithms::bellmanFord(const Graph& graph, int src, std::vector<double>& dist) {
    int numNodes = graph.getNumNodes();
    const double INF = std::numeric_limits<double>::infinity();
    dist.assign(numNodes, INF);
    dist[src] = 0.0;

    std::vector<Edge> allEdges;
    for (int u = 0; u < numNodes; u++) {
        for (const auto& neighbor : graph.getAdjList(u)) {
            allEdges.push_back(Edge(u, neighbor.to, neighbor.distance));
        }
    }

    for (int i = 1; i <= numNodes - 1; i++) {
        for (const auto& edge : allEdges) {
            if (dist[edge.src] != INF && dist[edge.src] + edge.weight < dist[edge.dest]) {
                dist[edge.dest] = dist[edge.src] + edge.weight;
            }
        }
    }

    for (const auto& edge : allEdges) {
        if (dist[edge.src] != INF && dist[edge.src] + edge.weight < dist[edge.dest]) {
            return false; 
        }
    }

    return true;
}

std::vector<std::vector<double>> NetworkAlgorithms::floydWarshall(const Graph& graph, OptimizationCriterion criterion) {
    int numNodes = graph.getNumNodes();
    const double INF = std::numeric_limits<double>::infinity();
    
    std::vector<std::vector<double>> dist(numNodes, std::vector<double>(numNodes, INF));

    for (int u = 0; u < numNodes; u++) {
        dist[u][u] = 0.0;
        for (const auto& neighbor : graph.getAdjList(u)) {
            double weight = (criterion == OptimizationCriterion::TIME) ? static_cast<double>(neighbor.travelTime) : neighbor.distance;
            dist[u][neighbor.to] = std::min(dist[u][neighbor.to], weight);
        }
    }

    for (int k = 0; k < numNodes; k++) {
        for (int i = 0; i < numNodes; i++) {
            for (int j = 0; j < numNodes; j++) {
                if (dist[i][k] != INF && dist[k][j] != INF) {
                    if (dist[i][k] + dist[k][j] < dist[i][j]) {
                        dist[i][j] = dist[i][k] + dist[k][j];
                    }
                }
            }
        }
    }
    return dist;
}

double NetworkAlgorithms::maxFlow(const Graph& graph, int source, int sink) {
    int numNodes = graph.getNumNodes();

    std::vector<std::vector<double>> capacity(numNodes, std::vector<double>(numNodes, 0.0));
    for (int u = 0; u < numNodes; u++) {
        for (const auto& neighbor : graph.getAdjList(u)) {
            capacity[u][neighbor.to] += neighbor.distance;
        }
    }

    double totalMaxFlow = 0.0;
    std::vector<int> parent(numNodes);

    while (true) {
        std::fill(parent.begin(), parent.end(), -1);
        std::queue<int> q;
        
        q.push(source);
        parent[source] = source;

        while (!q.empty() && parent[sink] == -1) {
            int curr = q.front();
            q.pop();

            for (int next = 0; next < numNodes; next++) {
                if (parent[next] == -1 && capacity[curr][next] > 0) {
                    parent[next] = curr;
                    q.push(next);
                }
            }
        }

        if (parent[sink] == -1) break;

        double bottleneck = std::numeric_limits<double>::infinity();
        for (int v = sink; v != source; v = parent[v]) {
            int u = parent[v];
            bottleneck = std::min(bottleneck, capacity[u][v]);
        }

        for (int v = sink; v != source; v = parent[v]) {
            int u = parent[v];
            capacity[u][v] -= bottleneck;
            capacity[v][u] += bottleneck;
        }

        totalMaxFlow += bottleneck;
    }

    return totalMaxFlow;
}