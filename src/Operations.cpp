#include "../include/Operations.hpp"
#include <algorithm>
#include <iostream>
#include <random>
#include <chrono>

Operations::Operations(const Graph& g) : graph(g) {}

std::vector<TrainInterval> Operations::maxTrainsOnPlatform(
    const std::vector<TrainInterval>& intervals) {
    
    if (intervals.empty()) {
        return {};
    }
    
    std::vector<TrainInterval> sortedIntervals = intervals;
    std::sort(sortedIntervals.begin(), sortedIntervals.end());
    
    std::vector<TrainInterval> selected;
    selected.push_back(sortedIntervals[0]);
    
    int lastEndTime = sortedIntervals[0].end;
    
    for (size_t i = 1; i < sortedIntervals.size(); i++) {
        if (sortedIntervals[i].start >= lastEndTime) {
            selected.push_back(sortedIntervals[i]);
            lastEndTime = sortedIntervals[i].end;
        }
    }
    
    return selected;
}

void Operations::addTrainToQueue(const Train& train) {
    dispatchQueue.push(train);
    std::cout << "\tTrain " << train.name << " (priority: " << train.priority << ") added to dispatch queue." << std::endl;
}

Train Operations::getNextTrain() {
    if (dispatchQueue.empty()) {
        throw std::runtime_error("Dispatch queue is empty!");
    }
    
    Train next = dispatchQueue.top();
    dispatchQueue.pop();
    return next;
}

bool Operations::isQueueEmpty() const {
    return dispatchQueue.empty();
}

int Operations::getQueueSize() const {
    return dispatchQueue.size();
}

void Operations::printQueue() const {
    if (dispatchQueue.empty()) {
        std::cout << "Dispatch queue is empty." << std::endl;
        return;
    }
    
    auto tempQueue = dispatchQueue;
    std::cout << "\n===== Dispatch Queue =====" << std::endl;
    int position = 1;
    while (!tempQueue.empty()) {
        Train t = tempQueue.top();
        tempQueue.pop();
        std::cout << position++ << ". Train " << t.name << " | Priority: " << t.priority << " | Delay: " << t.delay << " min";
        if (t.isEmergency) {
            std::cout << "\tEMERGENCY";
        }
        std::cout << std::endl;
    }
}

double Operations::averageDailyTrips(const std::vector<int>& dailyTrips) {
    if (dailyTrips.empty()) {
        return 0.0;
    }
    
    double sum = 0;
    for (int trips : dailyTrips) {
        sum += trips;
    }
    return sum / dailyTrips.size();
}

std::vector<std::pair<std::string, int>> Operations::topKStations(
    const std::vector<std::pair<int, int>>& stationTraffic, int k) {
    
    if (stationTraffic.empty() || k <= 0) {
        return {};
    }

    std::vector<std::pair<int, int>> sortedTraffic = stationTraffic;
    int limit = std::min(k, (int)sortedTraffic.size());

    std::partial_sort(sortedTraffic.begin(), sortedTraffic.begin() + limit, sortedTraffic.end(), [](const auto& a, const auto& b) {return a.second > b.second;});
    
    std::vector<std::pair<std::string, int>> result;
    for (int i = 0; i < limit; i++) {
        std::string stationName = graph.getStationName(sortedTraffic[i].first);
        result.push_back({stationName, sortedTraffic[i].second});
    }
    
    return result;
}

void Operations::simulatePassengerArrival(int numPassengers, int timeWindow) {
    int numNodes = graph.getNumNodes();
    if (numNodes == 0 || numPassengers <= 0 || timeWindow <= 0) {
        std::cout << "Invalid simulation parameters or empty graph." << std::endl;
        return;
    }

    std::cout << "\n===== Passenger Arrival Simulation =====" << std::endl;
    std::cout << "Total passengers: " << numPassengers << std::endl;
    std::cout << "Time window: " << timeWindow << " minutes" << std::endl;
    
    std::random_device rd;
    std::mt19937 generator(rd());
    std::uniform_int_distribution<int> timeDist(0, timeWindow);
    std::uniform_int_distribution<int> stationDist(0, numNodes - 1);
    
    std::vector<std::vector<int>> passengerTimes(numNodes);
    
    for (int i = 0; i < numPassengers; i++) {
        int stationId = stationDist(generator);
        int arrivalTime = timeDist(generator);
        passengerTimes[stationId].push_back(arrivalTime);
    }
    
    std::cout << "\nPassenger distribution across stations:" << std::endl;
    for (int i = 0; i < numNodes; i++) {
        if (!passengerTimes[i].empty()) {
            std::sort(passengerTimes[i].begin(), passengerTimes[i].end());
            
            std::cout << "  " << graph.getStationName(i) << ": " << passengerTimes[i].size() << " passengers";
            
            std::cout << " (times: ";
            int showCount = std::min(5, (int)passengerTimes[i].size());
            for (int j = 0; j < showCount; j++) {
                std::cout << passengerTimes[i][j];
                if (j < showCount - 1) {
                    std::cout << ", ";
                }
            }
            if (passengerTimes[i].size() > 5) {
                std::cout << ", ...";
            }
            std::cout << ")" << std::endl;
        }
    }
    
    int totalArrivals = 0;
    for (const auto& times : passengerTimes) {
        totalArrivals += times.size();
    }
    std::cout << "\n\tTotal simulated passengers: " << totalArrivals << std::endl;
}