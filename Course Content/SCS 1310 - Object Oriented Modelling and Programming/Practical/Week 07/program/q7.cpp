#include <iostream>
#include <string>
using namespace std;

class Route {
private:
    const int routeID;
    string routeName;

public:
    Route(int id, string name)
        : routeID(id), routeName(name) {}

    void displayRoute() const {
        cout << "Route ID: " << routeID << endl;
        cout << "Route Name: " << routeName << endl;
    }
};

class BusMonitor {
private:
    int busNumber;
    Route route;
    static int busCount;

public:
    BusMonitor(int busNumber, int routeID, string routeName)
        : busNumber(busNumber), route(routeID, routeName) {
        busCount++;
    }

    void displayBus() const {
        cout << "Bus Number: " << busNumber << endl;
        route.displayRoute();
    }

    static void displayBusCount() {
        cout << "Total Buses: " << busCount << endl;
    }
};

int BusMonitor::busCount = 0;

int main() {
    BusMonitor b1(101, 1, "Colombo - Kandy");
    BusMonitor b2(102, 2, "Colombo - Galle");

    b1.displayBus();

    cout << endl;

    b2.displayBus();

    cout << endl;

    BusMonitor::displayBusCount();

    return 0;
}
