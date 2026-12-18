#include <iostream>
#include <string>
using namespace std;

class Route {
private:
    int routeID;
    string routeName;
    double Distance;
public:
    Route(int id, string name, double distance)
        : routeID(id), routeName(name), Distance(distance) {}

    void displayRoute() {
        cout << "Route ID: " << routeID << endl;
        cout << "Route Name: " << routeName << endl;
        cout << "Distance: " << Distance << " km" << endl;
    }
};

class Bus {
private:
    int busNumber;
    int capacity;
    Route routeDetails;
public:
    Bus(int number, int cap, int id, string name, double distance)
        : busNumber(number), capacity(cap),
          routeDetails(id, name, distance) {}

    void displayBus() {
        cout << "\nBus Number: " << busNumber << endl;
        cout << "Capacity: " << capacity << endl;
        routeDetails.displayRoute();
    }
};
int main() {
    Bus b1(101, 50, 1, "Colombo - Kandy", 120.5);
    Bus b2(102, 40, 2, "Colombo - Galle", 125.0);
    b1.displayBus();
    b2.displayBus();
}
