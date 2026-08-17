#ifndef OPERATIONS_HPP
#define OPERATIONS_HPP

#include "Graph.hpp"
#include <vector>
#include <queue>
#include <string>
#include <utility>

struct TrainInterval {
    int id;        
    int start;    
    int end;  
    
    TrainInterval(int _id, int _start, int _end) : id(_id), start(_start), end(_end) {}
    
    bool operator<(const TrainInterval& other) const {
        if (end != other.end){
            return end < other.end;
        }
        return start < other.start;
    }
};


struct Train {
    int id;
    std::string name;
    int priority; 
    int delay; 
    bool isEmergency;
    
    Train(int _id, const std::string& _name, int _priority, int _delay, bool _emergency): id(_id), name(_name), priority(_priority), delay(_delay), isEmergency(_emergency) {}
    
    bool operator>(const Train& other) const {
        if (isEmergency != other.isEmergency){
            return !isEmergency; 
        }

        if (priority != other.priority) {
            return priority > other.priority;
        }
        
        return delay > other.delay;
    }
};

class Operations {
private:
    const Graph& graph;
    
    std::priority_queue<Train, std::vector<Train>, std::greater<Train>> dispatchQueue;

public:
    Operations(const Graph& g);

    std::vector<TrainInterval> maxTrainsOnPlatform(const std::vector<TrainInterval>& intervals);
    
    void addTrainToQueue(const Train& train);
    Train getNextTrain();
    bool isQueueEmpty() const;
    int getQueueSize() const;
    void printQueue() const;
    
    double averageDailyTrips(const std::vector<int>& dailyTrips);
    std::vector<std::pair<std::string, int>> topKStations(const std::vector<std::pair<int, int>>& stationTraffic, int k);
    
    void simulatePassengerArrival(int numPassengers, int timeWindow);
};

#endif