#ifndef PASSENGER_H
#define PASSENGER_H

#include <string>
#include "Flight.h"

class Passenger {
private:
    std::string passengerId;
    std::string name;
    int age;
    std::string contactNumber;
    std::string flightNumber;
    int bookedSeats;

public:
    Passenger(std::string id, std::string pname, int page, 
              std::string contact, std::string flightNum, int seats);
    
    // Getters
    std::string getPassengerId() const;
    std::string getName() const;
    int getAge() const;
    std::string getContactNumber() const;
    std::string getFlightNumber() const;
    int getBookedSeats() const;
    
    void displayPassengerInfo() const;
};

#endif