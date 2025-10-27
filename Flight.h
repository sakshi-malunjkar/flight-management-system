#ifndef FLIGHT_H
#define FLIGHT_H

#include <string>
#include <vector>
#include <iostream>

class Flight {
private:
    std::string flightNumber;
    std::string airline;
    std::string source;
    std::string destination;
    std::string departureTime;
    std::string arrivalTime;
    int totalSeats;
    int availableSeats;
    double fare;

public:
    // Default constructor
    Flight() : flightNumber(""), airline(""), source(""), destination(""), 
               departureTime(""), arrivalTime(""), totalSeats(0), 
               availableSeats(0), fare(0.0) {}
    
    // Parameterized constructor
    Flight(std::string num, std::string air, std::string src, 
           std::string dest, std::string dep, std::string arr, 
           int seats, double price);
    
    // Getters
    std::string getFlightNumber() const;
    std::string getAirline() const;
    std::string getSource() const;
    std::string getDestination() const;
    std::string getDepartureTime() const;
    std::string getArrivalTime() const;
    int getTotalSeats() const;
    int getAvailableSeats() const;
    double getFare() const;
    
    // Setters
    void setAvailableSeats(int seats);
    void setFare(double newFare);
    
    // Utility functions
    bool bookSeats(int numSeats);
    void cancelSeats(int numSeats);
    void displayFlightInfo() const;
    
    // Operator for BST
    bool operator<(const Flight& other) const {
        return flightNumber < other.flightNumber;
    }
};

#endif