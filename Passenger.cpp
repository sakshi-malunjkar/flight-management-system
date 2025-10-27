#include "Passenger.h"
#include <iostream>

Passenger::Passenger(std::string id, std::string pname, int page, 
                     std::string contact, std::string flightNum, int seats)
    : passengerId(id), name(pname), age(page), contactNumber(contact),
      flightNumber(flightNum), bookedSeats(seats) {}

// Getters implementation
std::string Passenger::getPassengerId() const { return passengerId; }
std::string Passenger::getName() const { return name; }
int Passenger::getAge() const { return age; }
std::string Passenger::getContactNumber() const { return contactNumber; }
std::string Passenger::getFlightNumber() const { return flightNumber; }
int Passenger::getBookedSeats() const { return bookedSeats; }

void Passenger::displayPassengerInfo() const {
    std::cout << "Passenger ID: " << passengerId << std::endl;
    std::cout << "Name: " << name << std::endl;
    std::cout << "Age: " << age << std::endl;
    std::cout << "Contact: " << contactNumber << std::endl;
    std::cout << "Flight: " << flightNumber << std::endl;
    std::cout << "Booked Seats: " << bookedSeats << std::endl;
    std::cout << "----------------------------------------" << std::endl;
}