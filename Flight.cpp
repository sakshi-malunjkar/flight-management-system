#include "Flight.h"
#include <iostream>

Flight::Flight(std::string num, std::string air, std::string src, 
               std::string dest, std::string dep, std::string arr, 
               int seats, double price)
    : flightNumber(num), airline(air), source(src), destination(dest),
      departureTime(dep), arrivalTime(arr), totalSeats(seats), 
      availableSeats(seats), fare(price) {}

// Getters implementation
std::string Flight::getFlightNumber() const { return flightNumber; }
std::string Flight::getAirline() const { return airline; }
std::string Flight::getSource() const { return source; }
std::string Flight::getDestination() const { return destination; }
std::string Flight::getDepartureTime() const { return departureTime; }
std::string Flight::getArrivalTime() const { return arrivalTime; }
int Flight::getTotalSeats() const { return totalSeats; }
int Flight::getAvailableSeats() const { return availableSeats; }
double Flight::getFare() const { return fare; }

// Setters implementation
void Flight::setAvailableSeats(int seats) { availableSeats = seats; }
void Flight::setFare(double newFare) { fare = newFare; }

bool Flight::bookSeats(int numSeats) {
    if (numSeats <= availableSeats) {
        availableSeats -= numSeats;
        return true;
    }
    return false;
}

void Flight::cancelSeats(int numSeats) {
    availableSeats += numSeats;
    if (availableSeats > totalSeats) {
        availableSeats = totalSeats;
    }
}

void Flight::displayFlightInfo() const {
    std::cout << "Flight: " << flightNumber << " | " << airline << std::endl;
    std::cout << "Route: " << source << " -> " << destination << std::endl;
    std::cout << "Time: " << departureTime << " - " << arrivalTime << std::endl;
    std::cout << "Seats: " << availableSeats << "/" << totalSeats << std::endl;
    std::cout << "Fare: $" << fare << std::endl;
    std::cout << "----------------------------------------" << std::endl;
}