#include <iostream>
#include <sstream>
#include <string>
#include <map>
#include <vector>
#include <cstdlib>
#include <cstring>
#include <winsock2.h>
#include <ws2tcpip.h>
#include <fstream>
#include <algorithm>

#pragma comment(lib, "ws2_32.lib")

// Include your existing classes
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
        addFlight("AI101", "Air India", "DEL", "BOM", "08:00", "10:30", 5, 150.0);
        addFlight("AI102", "Air India", "BOM", "DEL", "11:00", "13:30", 5, 150.0);
        addFlight("6E201", "IndiGo", "DEL", "BLR", "09:00", "11:45", 5, 200.0);
        addFlight("6E202", "IndiGo", "BLR", "DEL", "12:30", "15:15", 5, 200.0);
        addFlight("SG301", "SpiceJet", "DEL", "MAA", "10:00", "13:00", 5, 180.0);
        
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

    std::string getAllFlightsJSON() {
        std::stringstream json;
        json << "[";
        for (size_t i = 0; i < flights.size(); ++i) {
            const Flight& flight = flights[i];
            json << "{";
            json << "\"flightNumber\":\"" << flight.getFlightNumber() << "\",";
            json << "\"airline\":\"" << flight.getAirline() << "\",";
            json << "\"source\":\"" << flight.getSource() << "\",";
            json << "\"destination\":\"" << flight.getDestination() << "\",";
            json << "\"departureTime\":\"" << flight.getDepartureTime() << "\",";
            json << "\"arrivalTime\":\"" << flight.getArrivalTime() << "\",";
            json << "\"availableSeats\":" << flight.getAvailableSeats() << ",";
            json << "\"totalSeats\":" << flight.getTotalSeats() << ",";
            json << "\"fare\":" << flight.getFare();
            json << "}";
            if (i < flights.size() - 1) json << ",";
        }
        json << "]";
        return json.str();
    }

    std::string bookTicketJSON(const std::string& flightNum, const std::string& name, 
                              int age, const std::string& contact, int seats) {
        auto it = std::find_if(flights.begin(), flights.end(),
            [&](const Flight& f) { return f.getFlightNumber() == flightNum; });
        
        std::stringstream json;
        
        if (it != flights.end()) {
            if (it->bookSeats(seats)) {
                std::string passengerId = "P" + std::to_string(passengerCounter++);
                Passenger newPassenger(passengerId, name, age, contact, flightNum, seats);
                passengers.push_back(newPassenger);
                
                json << "{";
                json << "\"status\":\"success\",";
                json << "\"passengerId\":\"" << passengerId << "\",";
                json << "\"totalAmount\":" << (it->getFare() * seats);
                json << "}";
            } else {
                std::string waitingEntry = name + "|" + flightNum + "|" + std::to_string(seats) + "|" + contact + "|" + std::to_string(age);
                waitingQueue.enqueue(waitingEntry);
                json << "{";
                json << "\"status\":\"waiting\",";
                json << "\"message\":\"Added to waiting list. Position: " << waitingQueue.getSize() << "\"";
                json << "}";
            }
        } else {
            json << "{";
            json << "\"status\":\"error\",";
            json << "\"message\":\"Flight not found\"";
            json << "}";
        }
        return json.str();
    }

    std::string cancelBookingJSON(const std::string& passengerId) {
        std::stringstream json;
        
        auto it = std::find_if(passengers.begin(), passengers.end(),
            [&](const Passenger& p) { return p.getPassengerId() == passengerId; });
        
        if (it != passengers.end()) {
            // Find corresponding flight
            auto flightIt = std::find_if(flights.begin(), flights.end(),
                [&](const Flight& f) { return f.getFlightNumber() == it->getFlightNumber(); });
            
            if (flightIt != flights.end()) {
                int canceledSeats = it->getBookedSeats();
                std::string flightNumber = it->getFlightNumber();
                std::string passengerName = it->getName();
                
                flightIt->cancelSeats(canceledSeats);
                passengers.erase(it);
                
                json << "{";
                json << "\"status\":\"success\",";
                json << "\"message\":\"Booking cancelled successfully\",";
                json << "\"freedSeats\":" << canceledSeats << ",";
                json << "\"flightNumber\":\"" << flightNumber << "\"";
                json << "}";
                
                // Check waiting list for this flight
                processWaitingList(flightNumber);
            } else {
                json << "{";
                json << "\"status\":\"error\",";
                json << "\"message\":\"Flight not found\"";
                json << "}";
            }
        } else {
            json << "{";
            json << "\"status\":\"error\",";
            json << "\"message\":\"Passenger ID not found\"";
            json << "}";
        }
        return json.str();
    }

    void processWaitingList(const std::string& flightNumber) {
    if (waitingQueue.isEmpty()) return;
    
    // Find the flight
    auto flightIt = std::find_if(flights.begin(), flights.end(),
        [&](const Flight& f) { return f.getFlightNumber() == flightNumber; });
    
    if (flightIt == flights.end()) return;
    
    // Temporary queue to hold passengers we can't process yet
    Queue<std::string> tempQueue;
    bool processedAny = false;
    
    while (!waitingQueue.isEmpty()) {
        std::string waitingPassenger = waitingQueue.dequeue();
        
        // Parse waiting passenger data: name|flight|seats|contact|age
        size_t pos1 = waitingPassenger.find('|');
        size_t pos2 = waitingPassenger.find('|', pos1 + 1);
        size_t pos3 = waitingPassenger.find('|', pos2 + 1);
        size_t pos4 = waitingPassenger.find('|', pos3 + 1);
        
        if (pos1 != std::string::npos && pos2 != std::string::npos && 
            pos3 != std::string::npos && pos4 != std::string::npos) {
            
            std::string name = waitingPassenger.substr(0, pos1);
            std::string waitFlight = waitingPassenger.substr(pos1 + 1, pos2 - pos1 - 1);
            int seats = std::stoi(waitingPassenger.substr(pos2 + 1, pos3 - pos2 - 1));
            std::string contact = waitingPassenger.substr(pos3 + 1, pos4 - pos3 - 1);
            int age = std::stoi(waitingPassenger.substr(pos4 + 1));
            
            if (waitFlight == flightNumber && flightIt->getAvailableSeats() >= seats) {
                // Book for waiting passenger
                if (flightIt->bookSeats(seats)) {
                    std::string passengerId = "P" + std::to_string(passengerCounter++);
                    Passenger newPassenger(passengerId, name, age, contact, flightNumber, seats);
                    passengers.push_back(newPassenger);
                    processedAny = true;
                    std::cout << "✅ Auto-booked waiting passenger: " << name << " on flight " << flightNumber << std::endl;
                } else {
                    tempQueue.enqueue(waitingPassenger);
                }
            } else {
                tempQueue.enqueue(waitingPassenger);
            }
        }
    }
    
    // Put remaining passengers back in waiting queue
    while (!tempQueue.isEmpty()) {
        waitingQueue.enqueue(tempQueue.dequeue());
    }
    
    if (processedAny) {
        std::cout << "🎉 Processed waiting list for flight " << flightNumber << std::endl;
    }
}

std::string getWaitingListJSON() {
    std::stringstream json;
    json << "[";
    
    if (waitingQueue.getSize() == 0) {
        json << "{";
        json << "\"totalWaiting\":0,";
        json << "\"message\":\"No passengers in waiting list\",";
        json << "\"details\":[]";
        json << "}";
    } else {
        json << "{";
        json << "\"totalWaiting\":" << waitingQueue.getSize() << ",";
        json << "\"message\":\"Currently " << waitingQueue.getSize() << " passengers in waiting list\",";
        json << "\"details\":[";
        
        // Get all waiting list entries
        std::vector<std::string> waitingEntries = waitingQueue.getAllElements();
        for (size_t i = 0; i < waitingEntries.size(); ++i) {
            const std::string& entry = waitingEntries[i];
            
            // Parse the entry: name|flight|seats|contact|age
            size_t pos1 = entry.find('|');
            size_t pos2 = entry.find('|', pos1 + 1);
            size_t pos3 = entry.find('|', pos2 + 1);
            size_t pos4 = entry.find('|', pos3 + 1);
            
            if (pos1 != std::string::npos && pos2 != std::string::npos && 
                pos3 != std::string::npos && pos4 != std::string::npos) {
                
                std::string name = entry.substr(0, pos1);
                std::string flight = entry.substr(pos1 + 1, pos2 - pos1 - 1);
                std::string seats = entry.substr(pos2 + 1, pos3 - pos2 - 1);
                std::string contact = entry.substr(pos3 + 1, pos4 - pos3 - 1);
                std::string age = entry.substr(pos4 + 1);
                
                json << "{";
                json << "\"position\":" << (i + 1) << ",";
                json << "\"name\":\"" << name << "\",";
                json << "\"flightNumber\":\"" << flight << "\",";
                json << "\"seats\":" << seats << ",";
                json << "\"contact\":\"" << contact << "\",";
                json << "\"age\":" << age;
                json << "}";
                
                if (i < waitingEntries.size() - 1) {
                    json << ",";
                }
            }
        }
        
        json << "]";
        json << "}";
    }
    json << "]";
    return json.str();
}
    std::string getAllPassengersJSON() {
        std::stringstream json;
        json << "[";
        for (size_t i = 0; i < passengers.size(); ++i) {
            const Passenger& passenger = passengers[i];
            json << "{";
            json << "\"passengerId\":\"" << passenger.getPassengerId() << "\",";
            json << "\"name\":\"" << passenger.getName() << "\",";
            json << "\"age\":" << passenger.getAge() << ",";
            json << "\"contact\":\"" << passenger.getContactNumber() << "\",";
            json << "\"flightNumber\":\"" << passenger.getFlightNumber() << "\",";
            json << "\"bookedSeats\":" << passenger.getBookedSeats();
            json << "}";
            if (i < passengers.size() - 1) json << ",";
        }
        json << "]";
        return json.str();
    }

    std::string getStatsJSON() {
        std::stringstream json;
        json << "{";
        json << "\"totalFlights\":" << flights.size() << ",";
        json << "\"totalPassengers\":" << passengers.size() << ",";
        json << "\"waitingList\":" << waitingQueue.getSize() << ",";
        json << "\"totalBookings\":" << passengers.size();
        json << "}";
        return json.str();
    }
};

class WebServer {
private:
    SOCKET serverSocket;
    FlightManagementSystem fms;
    int port;

public:
    WebServer(int p = 8081) : serverSocket(INVALID_SOCKET), port(p) {}

    bool initialize() {
        WSADATA wsaData;
        if (WSAStartup(MAKEWORD(2, 2), &wsaData) != 0) {
            std::cerr << "WSAStartup failed: " << WSAGetLastError() << std::endl;
            return false;
        }

        serverSocket = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);
        if (serverSocket == INVALID_SOCKET) {
            std::cerr << "Socket creation failed: " << WSAGetLastError() << std::endl;
            WSACleanup();
            return false;
        }

        int yes = 1;
        if (setsockopt(serverSocket, SOL_SOCKET, SO_REUSEADDR, (char*)&yes, sizeof(yes)) == SOCKET_ERROR) {
            std::cerr << "Setsockopt failed: " << WSAGetLastError() << std::endl;
        }

        sockaddr_in serverAddr;
        serverAddr.sin_family = AF_INET;
        serverAddr.sin_addr.s_addr = INADDR_ANY;
        serverAddr.sin_port = htons(port);

        if (bind(serverSocket, (sockaddr*)&serverAddr, sizeof(serverAddr)) == SOCKET_ERROR) {
            std::cerr << "Bind failed on port " << port << ": " << WSAGetLastError() << std::endl;
            
            port = 8082;
            serverAddr.sin_port = htons(port);
            
            if (bind(serverSocket, (sockaddr*)&serverAddr, sizeof(serverAddr)) == SOCKET_ERROR) {
                std::cerr << "Bind failed on port " << port << ": " << WSAGetLastError() << std::endl;
                closesocket(serverSocket);
                WSACleanup();
                return false;
            }
        }

        if (listen(serverSocket, 10) == SOCKET_ERROR) {
            std::cerr << "Listen failed: " << WSAGetLastError() << std::endl;
            closesocket(serverSocket);
            WSACleanup();
            return false;
        }

        std::cout << "✅ Server successfully started on port " << port << std::endl;
        return true;
    }

    std::string readFile(const std::string& filename) {
        std::ifstream file(filename);
        if (!file.is_open()) {
            std::cerr << "Cannot open file: " << filename << std::endl;
            return "File not found: " + filename;
        }
        std::string content((std::istreambuf_iterator<char>(file)), 
                           std::istreambuf_iterator<char>());
        return content;
    }

    void handleRequest(SOCKET clientSocket, const std::string& request) {
        std::stringstream response;
        
        std::cout << "📨 Handling request..." << std::endl;
        
        // API Routes
        if (request.find("GET /api/flights") != std::string::npos) {
            std::string flightsJson = fms.getAllFlightsJSON();
            response << "HTTP/1.1 200 OK\r\n";
            response << "Content-Type: application/json\r\n";
            response << "Access-Control-Allow-Origin: *\r\n";
            response << "Content-Length: " << flightsJson.length() << "\r\n";
            response << "\r\n";
            response << flightsJson;
            std::cout << "📊 Sent flights data" << std::endl;
        }
        else if (request.find("GET /api/stats") != std::string::npos) {
            std::string statsJson = fms.getStatsJSON();
            response << "HTTP/1.1 200 OK\r\n";
            response << "Content-Type: application/json\r\n";
            response << "Access-Control-Allow-Origin: *\r\n";
            response << "Content-Length: " << statsJson.length() << "\r\n";
            response << "\r\n";
            response << statsJson;
            std::cout << "📈 Sent stats data" << std::endl;
        }
        else if (request.find("GET /api/passengers") != std::string::npos) {
            std::string passengersJson = fms.getAllPassengersJSON();
            response << "HTTP/1.1 200 OK\r\n";
            response << "Content-Type: application/json\r\n";
            response << "Access-Control-Allow-Origin: *\r\n";
            response << "Content-Length: " << passengersJson.length() << "\r\n";
            response << "\r\n";
            response << passengersJson;
            std::cout << "👥 Sent passengers data" << std::endl;
        }
        else if (request.find("GET /api/waiting") != std::string::npos) {
            std::string waitingJson = fms.getWaitingListJSON();
            response << "HTTP/1.1 200 OK\r\n";
            response << "Content-Type: application/json\r\n";
            response << "Access-Control-Allow-Origin: *\r\n";
            response << "Content-Length: " << waitingJson.length() << "\r\n";
            response << "\r\n";
            response << waitingJson;
            std::cout << "⏳ Sent waiting list data" << std::endl;
        }
        else if (request.find("POST /api/book") != std::string::npos) {
            // Parse booking data
            std::string flightNum = "AI101";
            std::string name = "Demo User";
            int age = 25;
            std::string contact = "1234567890";
            int seats = 1;
            
            size_t bodyPos = request.find("\r\n\r\n");
            if (bodyPos != std::string::npos && bodyPos + 4 < request.length()) {
                std::string body = request.substr(bodyPos + 4);
                
                // Simple JSON parsing
                auto extractField = [&](const std::string& field) -> std::string {
                    size_t pos = body.find(field);
                    if (pos != std::string::npos) {
                        size_t start = body.find(":", pos) + 1;
                        size_t end = body.find(",", start);
                        if (end == std::string::npos) end = body.find("}", start);
                        if (start != std::string::npos && end != std::string::npos) {
                            std::string value = body.substr(start, end - start);
                            // Remove quotes and whitespace
                            value.erase(std::remove(value.begin(), value.end(), '\"'), value.end());
                            value.erase(std::remove(value.begin(), value.end(), ' '), value.end());
                            return value;
                        }
                    }
                    return "";
                };
                
                std::string extractedFlight = extractField("flightNumber");
                std::string extractedName = extractField("passengerName");
                std::string extractedAge = extractField("age");
                std::string extractedContact = extractField("contact");
                std::string extractedSeats = extractField("seats");
                
                if (!extractedFlight.empty()) flightNum = extractedFlight;
                if (!extractedName.empty()) name = extractedName;
                if (!extractedAge.empty()) age = std::stoi(extractedAge);
                if (!extractedContact.empty()) contact = extractedContact;
                if (!extractedSeats.empty()) seats = std::stoi(extractedSeats);
            }
            
            std::string bookingResult = fms.bookTicketJSON(flightNum, name, age, contact, seats);
            response << "HTTP/1.1 200 OK\r\n";
            response << "Content-Type: application/json\r\n";
            response << "Access-Control-Allow-Origin: *\r\n";
            response << "Content-Length: " << bookingResult.length() << "\r\n";
            response << "\r\n";
            response << bookingResult;
            std::cout << "🎫 Processed booking for flight: " << flightNum << std::endl;
        }
        else if (request.find("POST /api/cancel") != std::string::npos) {
            // Parse cancel data
            std::string passengerId = "";
            
            size_t bodyPos = request.find("\r\n\r\n");
            if (bodyPos != std::string::npos && bodyPos + 4 < request.length()) {
                std::string body = request.substr(bodyPos + 4);
                
                // Simple JSON parsing
                size_t pos = body.find("passengerId");
                if (pos != std::string::npos) {
                    size_t start = body.find(":", pos) + 1;
                    size_t end = body.find(",", start);
                    if (end == std::string::npos) end = body.find("}", start);
                    if (start != std::string::npos && end != std::string::npos) {
                        passengerId = body.substr(start, end - start);
                        passengerId.erase(std::remove(passengerId.begin(), passengerId.end(), '\"'), passengerId.end());
                        passengerId.erase(std::remove(passengerId.begin(), passengerId.end(), ' '), passengerId.end());
                    }
                }
            }
            
            std::string cancelResult = fms.cancelBookingJSON(passengerId);
            response << "HTTP/1.1 200 OK\r\n";
            response << "Content-Type: application/json\r\n";
            response << "Access-Control-Allow-Origin: *\r\n";
            response << "Content-Length: " << cancelResult.length() << "\r\n";
            response << "\r\n";
            response << cancelResult;
            std::cout << "❌ Processed cancellation for passenger: " << passengerId << std::endl;
        }
        else {
            // Serve HTML page
            std::string html = readFile("index.html");
            if (html.find("File not found") != std::string::npos) {
                html = R"(<html><body><h1>Flight Management System</h1><p>Server is running! Create index.html for full interface.</p></body></html>)";
            }
            response << "HTTP/1.1 200 OK\r\n";
            response << "Content-Type: text/html\r\n";
            response << "Content-Length: " << html.length() << "\r\n";
            response << "\r\n";
            response << html;
            std::cout << "🌐 Served HTML page" << std::endl;
        }

        int sendResult = send(clientSocket, response.str().c_str(), response.str().length(), 0);
        if (sendResult == SOCKET_ERROR) {
            std::cerr << "Send failed: " << WSAGetLastError() << std::endl;
        }
        closesocket(clientSocket);
    }

    void run() {
        std::cout << "=========================================" << std::endl;
        std::cout << "🚀 Enhanced Flight Management System" << std::endl;
        std::cout << "📍 Running on: http://localhost:" << port << std::endl;
        std::cout << "✨ New Features: Cancel Booking, Waiting List, Passenger List" << std::endl;
        std::cout << "📁 Make sure 'index.html' is in the same directory" << std::endl;
        std::cout << "🛑 Press Ctrl+C to stop the server" << std::endl;
        std::cout << "=========================================" << std::endl;
        
        while (true) {
            SOCKET clientSocket = accept(serverSocket, NULL, NULL);
            if (clientSocket == INVALID_SOCKET) {
                std::cerr << "Accept failed: " << WSAGetLastError() << std::endl;
                continue;
            }

            char buffer[4096];
            int bytesReceived = recv(clientSocket, buffer, sizeof(buffer) - 1, 0);
            if (bytesReceived > 0) {
                buffer[bytesReceived] = '\0';
                std::string request(buffer, bytesReceived);
                handleRequest(clientSocket, request);
            } else if (bytesReceived == 0) {
                std::cout << "Client disconnected" << std::endl;
            } else {
                std::cerr << "Recv failed: " << WSAGetLastError() << std::endl;
            }
        }
    }

    ~WebServer() {
        if (serverSocket != INVALID_SOCKET) {
            closesocket(serverSocket);
        }
        WSACleanup();
        std::cout << "👋 Server shut down successfully" << std::endl;
    }
};

int main() {
    std::cout << "Starting Enhanced Flight Management System Server..." << std::endl;
    
    WebServer server(8081);
    if (server.initialize()) {
        server.run();
    } else {
        std::cerr << "❌ Failed to start server!" << std::endl;
        std::cout << "Troubleshooting tips:" << std::endl;
        std::cout << "1. Make sure no other application is using ports 8081 or 8082" << std::endl;
        std::cout << "2. Try running as Administrator" << std::endl;
        std::cout << "3. Check if firewall is blocking the application" << std::endl;
    }
    
    return 0;
}