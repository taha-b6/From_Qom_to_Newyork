#include "./include/Graph.hpp"
#include "./include/NetworkAlgorithms.hpp"
#include "./include/Operations.hpp"
#include "./include/NetworkAnalyzer.hpp"
#include <iostream>
#include <iomanip>
#include <limits>
#include <string>

using namespace std;

void printRepeated(const string& str, int count) {
    for (int i = 0; i < count; ++i) {
        cout << str;
    }
}

void printSectionHeader(const string& title) {
    cout << "\n┌";
    printRepeated("─", 68);
    cout << "┐" << endl;
    cout << "│  " << left << setw(66) << title << "│" << endl;
    cout << "└";
    printRepeated("─", 68);
    cout << "┘" << endl;
}

int getStationIdFromUser(const Graph& graph, const string& prompt) {
    string name;
    cout << prompt;
    getline(cin, name);
    
    int id = graph.getStationId(name);
    if (id == -1) {
        cout << "\n\t- Error: Station '" << name << "' does not exist!" << endl;
        cout << "┌";
        printRepeated("─", 55);
        cout << "┐" << endl;
        cout << "│ Available Stations List                               │" << endl;
        cout << "├";
        printRepeated("─", 55);
        cout << "┤" << endl;
        for (const auto& station : graph.getStations()) {
            string fullName = station.name + " (" + station.persianName + ")";
            cout << "│  • " << left << setw(50) << fullName << "│" << endl;
        }
        cout << "└";
        printRepeated("─", 55);
        cout << "┘" << endl;
    }
    return id;
}

void printMenu() {
    cout << "\n╔";
    printRepeated("═", 68);
    cout << "╗" << endl;
    cout << "║               QOM METRO NETWORK MANAGEMENT SYSTEM                  ║" << endl;
    cout << "║          From Qom to New York - Algorithm Design Project           ║" << endl; 
    cout << "╠";
    printRepeated("═", 68);
    cout << "╣" << endl;
    
    cout << "║ -> Round 1: Initial Admission                                      ║" << endl;
    cout << "║   [01] Display Graph Information (T1.1)                            ║" << endl;
    cout << "║   [02] Check Station Reachability (T1.2)                           ║" << endl;
    cout << "║   [03] Shortest Path via Dijkstra (T1.3)                           ║" << endl;
    cout << "║                                                                    ║" << endl;
    cout << "║ -> Round 2: Infrastructure Design                                  ║" << endl;
    cout << "║   [04] Minimum Spanning Tree via Kruskal (T2.1 & T2.2)             ║" << endl;
    cout << "║   [05] Negative Cycle Detection via Bellman-Ford (T2.4)            ║" << endl;
    cout << "║   [06] Express Line Shortest Path (T2.3)                           ║" << endl;  
    cout << "║                                                                    ║" << endl;
    cout << "║ -> Round 3: Daily Operations                                       ║" << endl;
    cout << "║   [07] Maximum Platform Train Allocation (T3.1)                    ║" << endl;
    cout << "║   [08] Train Priority Queue Management (T3.2)                      ║" << endl;
    cout << "║   [09] Passenger Arrival Simulation (T3.4)                         ║" << endl;
    cout << "║   [10] Operational Data Analysis (T3.3)                            ║" << endl;
    cout << "║                                                                    ║" << endl;
    cout << "║ -> Round 4: Network Analysis & Evaluation                          ║" << endl;
    cout << "║   [11] All-Pairs Shortest Paths via Floyd-Warshall (T4.1)          ║" << endl;
    cout << "║   [12] Peak Hour Capacity Analysis via Max-Flow (T4.2)             ║" << endl;
    cout << "║   [13] Critical Network Infrastructure Analysis (T4.3)             ║" << endl;
    cout << "║   [14] Typo-Tolerant Station Search (T4.5)                         ║" << endl;
    cout << "║                                                                    ║" << endl;
    cout << "║   [00] Exit System                                                 ║" << endl;
    cout << "╚";
    printRepeated("═", 68);
    cout << "╝" << endl;
    cout << "-> Enter your choice [0-14]: ";
}

int main() {
    try {
        Graph qomGraph;
        NetworkAlgorithms algorithms;
        NetworkAnalyzer analyzer(qomGraph);
        Operations operations(qomGraph);
        
        cout << "\n\tNetwork Analyzer Initialized Successfully." << endl;
        cout << "\tActive Stations Count: " << qomGraph.getNumNodes() << endl;
        
        int choice;
        do {
            printMenu();
            if (!(cin >> choice)) {
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                cout << "\t- Invalid input! Please enter a numeric option." << endl;
                continue;
            }
            
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            
            switch (choice) {
                case 1: {
                    printSectionHeader("T1.1: Graph Topology & Station Overview");
                    qomGraph.printGraph();
                    break;
                }
                
                case 2: {
                    printSectionHeader("T1.2: Station Reachability Check");
                    string srcName, destName;
                    cout << "➤ Source Station (English): ";
                    getline(cin, srcName);
                    cout << "➤ Destination Station (English): ";
                    getline(cin, destName);
                    
                    int src = qomGraph.getStationId(srcName);
                    int dest = qomGraph.getStationId(destName);
                    
                    if (src == -1 || dest == -1) {
                        cout << "\t- Error: One or both station names are invalid!" << endl;
                        break;
                    }
                    
                    if (qomGraph.isReachable(src, dest)) {
                        cout << "\n\t---Path Status: Reachable---" << endl;
                        vector<int> path = qomGraph.findPath(src, dest);
                        if (!path.empty()) {
                            cout << "\tRoute: ";
                            for (size_t i = 0; i < path.size(); i++) {
                                cout << qomGraph.getStationName(path[i]);
                                if (i < path.size() - 1) {
                                    cout << " ──► ";
                                }
                            }
                            cout << endl;
                        }
                    } 
                    else {
                        cout << "\n\t- Path Status: Unreachable" << endl;
                    }
                    break;
                }
                
                case 3: {
                    printSectionHeader("T1.3: Shortest Path Routing (Dijkstra)");
                    string srcName;
                    cout << "➤ Source Station (English): ";
                    getline(cin, srcName);
                    
                    int src = qomGraph.getStationId(srcName);
                    if (src == -1) {
                        cout << "\t- Error: Station does not exist!" << endl;
                        break;
                    }
                    
                    vector<int> parent;
                    vector<int> dist = algorithms.dijkstra(qomGraph, src, parent);
                    
                    cout << "\n┌";
                    printRepeated("─", 45);
                    cout << "┬";
                    printRepeated("─", 15);
                    cout << "┐" << endl;
                    cout << "│ " << left << setw(43) << "Destination Station" << " │ " << setw(13) << "Distance" << " │" << endl;
                    cout << "├";
                    printRepeated("─", 45);
                    cout << "┼";
                    printRepeated("─", 15);
                    cout << "┤" << endl;
                    
                    for (size_t i = 0; i < dist.size(); i++) {
                        cout << "│ " << left << setw(43) << qomGraph.getStationName(i) << " │ ";
                        if (dist[i] < 1000000000) {
                            cout << right << setw(10) << dist[i] << " km │" << endl;
                        } 
                        else {
                            cout << right << setw(13) << "Unreachable │" << endl;
                        }
                    }
                    cout << "└";
                    printRepeated("─", 45);
                    cout << "┴";
                    printRepeated("─", 15);
                    cout << "┘" << endl;
                    break;
                }
                
                case 4: {
                    printSectionHeader("T2.1 & T2.2: Minimum Spanning Tree (Kruskal)");
                    int totalWeight = 0;
                    vector<Edge> mst = algorithms.kruskalMST(qomGraph, totalWeight);
                    
                    if (mst.empty()) {
                        cout << "\t- Error: Could not compute MST (Empty network or disconnected graph)." << endl;
                        break;
                    }
                    
                    cout << "\n\tMST Summary:" << endl;
                    cout << "  • Total Edges Included: " << mst.size() << endl;
                    cout << "  • Total Network Cost:   " << totalWeight << " km" << endl;
                    
                    cout << "\n┌";
                    printRepeated("─", 25);
                    cout << "┬";
                    printRepeated("─", 25);
                    cout << "┬";
                    printRepeated("─", 14);
                    cout << "┐" << endl;
                    cout << "│ " << left << setw(23) << "Station A" << " │ " << setw(23) << "Station B" << " │ " << setw(12) << "Weight" << " │" << endl;
                    cout << "├";
                    printRepeated("─", 25);
                    cout << "┼";
                    printRepeated("─", 25);
                    cout << "┼";
                    printRepeated("─", 14);
                    cout << "┤" << endl;
                    for (const auto& edge : mst) {
                        cout << "│ " << left << setw(23) << qomGraph.getStationName(edge.src)
                             << " │ " << setw(23) << qomGraph.getStationName(edge.dest)
                             << " │ " << right << setw(9) << edge.weight << " km │" << endl;
                    }
                    cout << "└";
                    printRepeated("─", 25);
                    cout << "┴";
                    printRepeated("─", 25);
                    cout << "┴";
                    printRepeated("─", 14);
                    cout << "┘" << endl;
                    break;
                }
                
                case 5: {
                    printSectionHeader("T2.4: Negative Cycle Detection (Bellman-Ford)");
                    string srcName;
                    cout << "➤ Source Station (English): ";
                    getline(cin, srcName);
                    
                    int src = qomGraph.getStationId(srcName);
                    if (src == -1) {
                        cout << "\t- Error: Station does not exist!" << endl;
                        break;
                    }
                    
                    vector<double> dist;
                    bool isGraphValid = algorithms.bellmanFord(qomGraph, src, dist);
                    
                    if (isGraphValid) {
                        cout << "\n\tNetwork Verification: No negative cycles present." << endl;
                        cout << "\n┌";
                        printRepeated("─", 40);
                        cout << "┬";
                        printRepeated("─", 15);
                        cout << "┐" << endl;
                        cout << "│ " << left << setw(38) << "Station" << " │ " << setw(13) << "Distance" << " │" << endl;
                        cout << "├";
                        printRepeated("─", 40);
                        cout << "┼";
                        printRepeated("─", 15);
                        cout << "┤" << endl;
                        for (size_t i = 0; i < dist.size(); i++) {
                            cout << "│ " << left << setw(38) << qomGraph.getStationName(i) << " │ ";
                            if (dist[i] < 1000000000) {
                                cout << right << fixed << setprecision(1) << setw(10) << dist[i] << " km │" << endl;
                            } 
                            else {
                                cout << right << setw(13) << "Unreachable │" << endl;
                            }
                        }
                        cout << "└";
                        printRepeated("─", 40);
                        cout << "┴";
                        printRepeated("─", 15);
                        cout << "┘" << endl;
                    } 
                    else {
                        cout << "\n !!! WARNING: Negative weight cycle detected in network!" << endl;
                    }
                    break;
                }
                           
                case 6: {
                    printSectionHeader("T2.3: Express Line Shortest Path (DAG)");
                    
                    vector<pair<int, int>> expressEdges = {
                        {0, 7},   
                        {7, 6},  
                        {7, 16}, 
                        {16, 6}  
                    };
                    
                    Graph expressGraph = qomGraph.buildExpressGraph(expressEdges);
                    
                    cout << "\n🛤️ Express Network Created with " << expressEdges.size() << " directed edges:" << endl;
                    for (const auto& edge : expressEdges) {
                        cout << "  • " << qomGraph.getStationName(edge.first) 
                            << " ──► " << qomGraph.getStationName(edge.second) << endl;
                    }
                    
                    string srcName, destName;
                    cout << "\n➤ Source Station (English): ";
                    getline(cin, srcName);
                    cout << "➤ Destination Station (English): ";
                    getline(cin, destName);
                    
                    int src = qomGraph.getStationId(srcName);
                    int dest = qomGraph.getStationId(destName);
                    
                    if (src == -1 || dest == -1) {
                        cout << "\t- Error: Invalid station name!" << endl;
                        break;
                    }
                    
                    vector<int> path = analyzer.shortestPathInDAG(src, dest, expressGraph);
                    
                    if (path.empty()) {
                        cout << "\n\t- No path exists between these stations in the express network." << endl;
                    } 
                    else {
                        cout << "\n\tShortest Path in Express Network:" << endl;
                        cout << "  ";
                        for (size_t i = 0; i < path.size(); i++) {
                            cout << qomGraph.getStationName(path[i]);
                            if (i < path.size() - 1) {
                                cout << " ──► ";
                            }
                        }
                        cout << endl;
                        
                        int totalDist = 0;
                        for (size_t i = 0; i < path.size() - 1; i++) {
                            for (const auto& neighbor : expressGraph.getAdjList(path[i])) {
                                if (neighbor.to == path[i + 1]) {
                                    totalDist += neighbor.distance;
                                    break;
                                }
                            }
                        }
                        cout << "  Total Distance: " << totalDist << " km" << endl;
                    }
                    break;
                }
                
                case 7: {
                    printSectionHeader("T3.1: Maximum Platform Train Scheduling");
                    
                    vector<TrainInterval> intervals = {
                        {1, 0, 30}, {2, 5, 20}, {3, 15, 35},
                        {4, 30, 50}, {5, 40, 60}, {6, 25, 45}
                    };
                    
                    cout << "\n\tInput Train Time Intervals:" << endl;
                    for (const auto& interval : intervals) {
                        cout << "  • Train #" << interval.id << " ──► [" 
                             << setw(2) << interval.start << " min - " 
                             << setw(2) << interval.end << " min]" << endl;
                    }
                    
                    vector<TrainInterval> selected = operations.maxTrainsOnPlatform(intervals);
                    
                    cout << "\n\tOptimization Result:" << endl;
                    cout << "  Max Compatible Capacity: " << selected.size() << " trains" << endl;
                    cout << "  Scheduled Queue:" << endl;
                    for (const auto& train : selected) {
                        cout << "-----Train #" << train.id << " ──► [" 
                             << setw(2) << train.start << " min - " 
                             << setw(2) << train.end << " min]" << endl;
                    }
                    break;
                }
                
                case 8: {
                    printSectionHeader("T3.2: Train Priority Dispatch Queue");
                    
                    operations.addTrainToQueue(Train(1, "Express A", 3, 5, false));
                    operations.addTrainToQueue(Train(2, "Emergency B", 1, 2, true));
                    operations.addTrainToQueue(Train(3, "Local C", 2, 10, false));
                    operations.addTrainToQueue(Train(4, "Emergency D", 1, 0, true));
                    
                    operations.printQueue();
                    
                    cout << "\n\tExecuting Priority Dispatching:" << endl;
                    while (!operations.isQueueEmpty()) {
                        Train next = operations.getNextTrain();
                        cout << "  • Departing: " << left << setw(15) << next.name 
                             << " | Priority: " << next.priority 
                             << (next.isEmergency ? " |  EMERGENCY STATUS" : "") << endl;
                    }
                    break;
                }
                
                case 9: {
                    printSectionHeader("T3.4: Passenger Traffic Simulation");
                    operations.simulatePassengerArrival(100, 60);
                    break;
                }
                
                case 10: {
                    printSectionHeader("T3.3: Operational Data Analysis (Bonus)");
                    
                    vector<int> dailyTrips = {120, 135, 110, 145, 130, 125, 140};
                    
                    vector<pair<int, int>> stationTraffic;
                    for (int i = 0; i < qomGraph.getNumNodes(); i++) {
                        stationTraffic.push_back({i, rand() % 200 + 50});
                    }
                    
                    double avg = operations.averageDailyTrips(dailyTrips);
                    cout << "\n\tDaily Trips Analysis:" << endl;
                    cout << "  Daily trip data: ";
                    for (int trips : dailyTrips) cout << trips << " ";
                    cout << endl;
                    cout << "  Average daily trips: " << fixed << setprecision(2) << avg << endl;
                    
                    int k = 5;
                    vector<pair<string, int>> topStations = operations.topKStations(stationTraffic, k);
                    
                    cout << "\n\tTop " << k << " Busiest Stations:" << endl;
                    cout << "┌";
                    printRepeated("─", 30);
                    cout << "┬";
                    printRepeated("─", 15);
                    cout << "┐" << endl;
                    cout << "│ " << left << setw(28) << "Station Name" << " │ " << setw(13) << "Passengers" << " │" << endl;
                    cout << "├";
                    printRepeated("─", 30);
                    cout << "┼";
                    printRepeated("─", 15);
                    cout << "┤" << endl;
                    for (const auto& station : topStations) {
                        cout << "│ " << left << setw(28) << station.first << " │ " << right << setw(10) << station.second << "    │" << endl;
                    }
                    cout << "└";
                    printRepeated("─", 30);
                    cout << "┴";
                    printRepeated("─", 15);
                    cout << "┘" << endl;
                    break;
                }

                case 11: {
                    printSectionHeader("T4.1: All-Pairs Shortest Paths (Floyd-Warshall)");
                    vector<vector<double>> allDist = algorithms.floydWarshall(qomGraph);
                    
                    int displayLimit = min(8, (int)allDist.size());
                    cout << "\nDistance Matrix Preview (First " << displayLimit << " Stations):\n" << endl;
                    
                    cout << setw(12) << " ";
                    for (int i = 0; i < displayLimit; i++) {
                        cout << setw(8) << qomGraph.getStationName(i).substr(0, 6);
                    }
                    cout << "\n";
                    printRepeated("─", 12 + displayLimit * 8);
                    cout << endl;
                    
                    for (int i = 0; i < displayLimit; i++) {
                        cout << left << setw(12) << qomGraph.getStationName(i).substr(0, 10);
                        for (int j = 0; j < displayLimit; j++) {
                            if (allDist[i][j] >= 1000000000) {
                                cout << right << setw(8) << "INF";
                            }
                            else {
                                cout << right << setw(8) << allDist[i][j];
                            }
                        }
                        cout << endl;
                    }
                    break;
                }
                
                case 12: {
                    printSectionHeader("T4.2: Maximum Passenger Capacity (Max-Flow)");
                    string srcName, destName;
                    cout << "➤ Source Station (English): ";
                    getline(cin, srcName);
                    cout << "➤ Destination Station (English): ";
                    getline(cin, destName);
                    
                    int src = qomGraph.getStationId(srcName);
                    int dest = qomGraph.getStationId(destName);
                    
                    if (src == -1 || dest == -1) {
                        cout << "\t- Error: Invalid station input!" << endl;
                        break;
                    }
                    
                    double maxFlow = algorithms.maxFlow(qomGraph, src, dest);
                    cout << "\n\tMax Throughput Capacity: " << maxFlow << " passengers/hour (" 
                        << srcName << " ──► " << destName << ")" << endl;
                    break;
                }
                
                case 13: {
                    printSectionHeader("T4.3: Network Vulnerability & Critical Infrastructure Analysis");
                    
                    vector<int> articulationPoints = analyzer.getArticulationPoints();
                    vector<pair<int, int>> bridges = analyzer.getBridges();
                    
                    cout << "\n\tCritical Cut-Nodes (Articulation Stations):" << endl;
                    if (articulationPoints.empty()) {
                        cout << "  \tNo single-point-of-failure stations found." << endl;
                    } 
                    else {
                        for (int id : articulationPoints) {
                            cout << "  * " << qomGraph.getStationName(id) 
                                 << " (" << qomGraph.getStations()[id].persianName << ")" << endl;
                        }
                    }
                    
                    cout << "\n\tCritical Cut-Edges (Bridge Routes):" << endl;
                    if (bridges.empty()) {
                        cout << "  \tNo single-point-of-failure routes found." << endl;
                    } 
                    else {
                        for (const auto& bridge : bridges) {
                            cout << "\t" << qomGraph.getStationName(bridge.first) 
                                 << " ════ " << qomGraph.getStationName(bridge.second) << endl;
                        }
                    }
                    break;
                }
                
                case 14: {
                    printSectionHeader("T4.5: Fuzzy Station Search (Levenshtein Distance)");
                    string query;
                    cout << "➤ Enter Station Query (Typo-Tolerant): ";
                    getline(cin, query);
                    
                    string result = analyzer.findClosestStation(query);
                    if (!result.empty()) {
                        int id = qomGraph.getStationId(result);
                        cout << "\n\tBest Match Found: " << result << endl;
                        if (id != -1) {
                            cout << "   Persian Name: " << qomGraph.getStations()[id].persianName << endl;
                        }
                    } 
                    else {
                        cout << "\n\t- Search Failed: No matching station within distance threshold." << endl;
                    }
                    break;
                }
                
                case 0: {
                    cout << "\n\tTerminating Metro Operations Control Center system..." << endl;
                    break;
                }
                
                default: {
                    cout << "\t- Invalid Choice! Please enter a valid menu index [0-14]." << endl;
                }
            }
            
            if (choice != 0) {
                cout << "\n⏎ Press Enter to return to main menu...";
                cin.get();
            }
            
        } while (choice != 0);
        
        cout << "\n\tProject 'From Qom to New York' - Intelligent Transportation Systems Team" << endl;
        cout << "   Execution Complete." << endl;
        
    } 
    catch (const std::exception& e) {
        std::cerr << "\t- System Error: " << e.what() << std::endl;
        return 1;
    }
    
    return 0;
}