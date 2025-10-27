CXX = g++
CXXFLAGS = -std=c++11 -Wall
TARGET = flight_management
OBJS = main.o Flight.o Passenger.o

$(TARGET): $(OBJS)
	$(CXX) $(CXXFLAGS) -o $(TARGET) $(OBJS)

main.o: main.cpp Flight.h Passenger.h BST.h Graph.h Queue.h
	$(CXX) $(CXXFLAGS) -c main.cpp

Flight.o: Flight.cpp Flight.h
	$(CXX) $(CXXFLAGS) -c Flight.cpp

Passenger.o: Passenger.cpp Passenger.h
	$(CXX) $(CXXFLAGS) -c Passenger.cpp

clean:
	rm -f $(OBJS) $(TARGET)

run: $(TARGET)
	./$(TARGET)