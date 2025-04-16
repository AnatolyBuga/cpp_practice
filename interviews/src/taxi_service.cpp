#include <iostream>
#include <memory>  // for std::unique_ptr
#include <map>
#include <vector>

class PayStrategy{

};


class Trip{
public:
    double distance;
    double time;
public:
    Trip(double dist, double tm): distance(dist), time(tm) {}
    
};

class Driver {
public:
    Driver() {};

    // copy constructor
    Driver(const Driver& a){
        std::cout<< "Driver copy"<<std::endl;
    }; 

};

class TaxiService{
private:
    int nextDriverId = 0;
    std::map<int, std::vector<Trip>> drivers;
public:
    void registerDriver(const Driver& driver) {
            // copies Driver
        // drivers[driver].push_back(trip);
        int id = nextDriverId++;
        // drivers.emplace(id, std::vector<Trip>{});
        // Automatically inserts
        drivers[id];
    }
    void printTrips() const {
        for (const auto& [id, trips] : drivers) {
            std::cout << "Driver [" << id << "] "  << ":\n";
            for (const auto& trip : trips) {
                std::cout << "  → " << trip.time << " (" << trip.distance << " km)\n";
            }
        }
    }

};


void taxi_service_playground(){
    // Heap Allocate - must delete
    TaxiService* taxi_service = new TaxiService();
    delete taxi_service;

    std::unique_ptr<TaxiService> taxi_service2 = std::make_unique<TaxiService>();

    Driver d;

    taxi_service2->registerDriver(d);

    taxi_service2->printTrips();

};