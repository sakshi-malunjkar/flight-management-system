#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
#include "Flight.h"
#include "Passenger.h"
#include "BST.h"
#include "Graph.h"
#include "Queue.h"

class FlightManagementSystem {
private:
    std::vector<Flight> flights;
    std::vector<Passenger> passengers;
    BST<Flight> flightBST;
    Graph routeGraph;
    Queue<std::string> waitingQueue;
    int passengerCounter;

public:
    FlightManagementSystem() : passengerCounter(1000) {
        initializeData();
    }

    void initializeData() {
        // Add sample flights
        addFlight("AI101", "Air India", "DEL", "BOM", "08:00", "10:30", 180, 150.0);
        addFlight("AI102", "Air India", "BOM", "DEL", "11:00", "13:30", 180, 150.0);
        addFlight("6E201", "IndiGo", "DEL", "BLR", "09:00", "11:45", 180, 200.0);
        addFlight("6E202", "IndiGo", "BLR", "DEL", "12:30", "15:15", 180, 200.0);
        addFlight("SG301", "SpiceJet", "DEL", "MAA", "10:00", "13:00", 180, 180.0);
        
        // Initialize route graph
        routeGraph.addEdge("DEL", "BOM", 1);
        routeGraph.addEdge("DEL", "BLR", 2);
        routeGraph.addEdge("DEL", "MAA", 2.5);
        routeGraph.addEdge("BOM", "BLR", 1);
        routeGraph.addEdge("BOM", "MAA", 1.5);
    }

    void addFlight(const std::string& num, const std::string& air, 
                   const std::string& src, const std::string& dest,
                   const std::string& dep, const std::string& arr,
                   int seats, double fare) {
        Flight newFlight(num, air, src, dest, dep, arr, seats, fare);
        flights.push_back(newFlight);
        flightBST.insert(num, newFlight);
    }

    void displayAllFlights() {
        std::cout << "\n=== ALL AVAILABLE FLIGHTS ===" << std::endl;
        for (const auto& flight : flights) {
            flight.displayFlightInfo();
        }
    }

    void searchFlightByNumber() {
        std::string flightNum;
        std::cout << "Enter Flight Number: ";
        std::cin >> flightNum;
        
        Flight* result = flightBST.search(flightNum);
if (result != nullptr) {
    std::cout << "\n=== FLIGHT FOUND ===" << std::endl;
    result->displayFlightInfo();
} else {
    std::cout << "Flight not found!" << std::endl;
}
    }

    void searchFlightsByRoute() {
        std::string src, dest;
        std::cout << "Enter Source: ";
        std::cin >> src;
        std::cout << "Enter Destination: ";
        std::cin >> dest;
        
        std::cout << "\n=== FLIGHTS FROM " << src << " TO " << dest << " ===" << std::endl;
        bool found = false;
        for (const auto& flight : flights) {
            if (flight.getSource() == src && flight.getDestination() == dest) {
                flight.displayFlightInfo();
                found = true;
            }
        }
        
        if (!found) {
            std::cout << "No flights found for this route!" << std::endl;
        }
    }

    void bookTicket() {
        std::string flightNum, name, contact;
        int age, seats;
        
        std::cout << "Enter Flight Number: ";
        std::cin >> flightNum;
        std::cout << "Enter Passenger Name: ";
        std::cin >> name;
        std::cout << "Enter Age: ";
        std::cin >> age;
        std::cout << "Enter Contact Number: ";
        std::cin >> contact;
        std::cout << "Enter Number of Seats: ";
        std::cin >> seats;
        
        // Find flight
        auto it = std::find_if(flights.begin(), flights.end(),
            [&](const Flight& f) { return f.getFlightNumber() == flightNum; });
        
        if (it != flights.end()) {
            if (it->bookSeats(seats)) {
                std::string passengerId = "P" + std::to_string(passengerCounter++);
                Passenger newPassenger(passengerId, name, age, contact, flightNum, seats);
                passengers.push_back(newPassenger);
                
                std::cout << "\n=== BOOKING CONFIRMED ===" << std::endl;
                std::cout << "Passenger ID: " << passengerId << std::endl;
                std::cout << "Total Amount: $" << (it->getFare() * seats) << std::endl;
            } else {
                std::cout << "Not enough seats available! Added to waiting list." << std::endl;
                waitingQueue.enqueue(name);
            }
        } else {
            std::cout << "Flight not found!" << std::endl;
        }
    }

    void cancelTicket() {
        std::string passengerId;
        std::cout << "Enter Passenger ID: ";
        std::cin >> passengerId;
        
        auto it = std::find_if(passengers.begin(), passengers.end(),
            [&](const Passenger& p) { return p.getPassengerId() == passengerId; });
        
        if (it != passengers.end()) {
            // Find corresponding flight
            auto flightIt = std::find_if(flights.begin(), flights.end(),
                [&](const Flight& f) { return f.getFlightNumber() == it->getFlightNumber(); });
            
            if (flightIt != flights.end()) {
                flightIt->cancelSeats(it->getBookedSeats());
                std::cout << "Booking cancelled successfully!" << std::endl;
                
                // Check waiting list
                if (!waitingQueue.isEmpty()) {
                    std::string nextPassenger = waitingQueue.dequeue();
                    std::cout << "Notified " << nextPassenger << " from waiting list." << std::endl;
                }
                
                passengers.erase(it);
            }
        } else {
            std::cout << "Passenger ID not found!" << std::endl;
        }
    }

    void displayPassengers() {
        std::cout << "\n=== ALL PASSENGERS ===" << std::endl;
        for (const auto& passenger : passengers) {
            passenger.displayPassengerInfo();
        }
    }

    void findShortestRoute() {
        std::string src, dest;
        std::cout << "Enter Source Airport Code: ";
        std::cin >> src;
        std::cout << "Enter Destination Airport Code: ";
        std::cin >> dest;
        
        std::vector<std::string> path = routeGraph.shortestPath(src, dest);
        
        if (path.size() > 1) {
            std::cout << "\nShortest Route: ";
            for (size_t i = 0; i < path.size(); i++) {
                std::cout << path[i];
                if (i != path.size() - 1) {
                    std::cout << " -> ";
                }
            }
            std::cout << std::endl;
        } else {
            std::cout << "No route found!" << std::endl;
        }
    }

    void showWaitingList() {
        std::cout << "\n=== WAITING LIST ===" << std::endl;
        std::cout << "Waiting passengers: " << waitingQueue.getSize() << std::endl;
    }

    void run() {
        int choice;
        do {
            std::cout << "\n=== FLIGHT MANAGEMENT SYSTEM ===" << std::endl;
            std::cout << "1. Display All Flights" << std::endl;
            std::cout << "2. Search Flight by Number" << std::endl;
            std::cout << "3. Search Flights by Route" << std::endl;
            std::cout << "4. Book Ticket" << std::endl;
            std::cout << "5. Cancel Ticket" << std::endl;
            std::cout << "6. Display All Passengers" << std::endl;
            std::cout << "7. Find Shortest Route" << std::endl;
            std::cout << "8. Show Waiting List" << std::endl;
            std::cout << "9. Exit" << std::endl;
            std::cout << "Enter your choice: ";
            std::cin >> choice;
            
            switch (choice) {
                case 1: displayAllFlights(); break;
                case 2: searchFlightByNumber(); break;
                case 3: searchFlightsByRoute(); break;
                case 4: bookTicket(); break;
                case 5: cancelTicket(); break;
                case 6: displayPassengers(); break;
                case 7: findShortestRoute(); break;
                case 8: showWaitingList(); break;
                case 9: std::cout << "Thank you for using Flight Management System!" << std::endl; break;
                default: std::cout << "Invalid choice! Please try again." << std::endl;
            }
        } while (choice != 9);
    }
};

int main() {
    FlightManagementSystem fms;
    fms.run();
    return 0;
}