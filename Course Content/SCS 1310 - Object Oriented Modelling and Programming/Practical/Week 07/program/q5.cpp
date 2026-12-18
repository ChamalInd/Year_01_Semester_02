#include <iostream>
#include <string>
using namespace std;

class RegisteredRoute {
private:
    const int routeID;
    string routeName;
    double Distance;

public:
    RegisteredRoute(int id, string name, double distance)
        : routeID(id), routeName(name), Distance(distance) {}

    void displayRoute() const {
        cout << "Route ID: " << routeID << endl;
        cout << "Route Name: " << routeName << endl;
        cout << "Distance: " << Distance << " km" << endl;
    }
};

void printRouteDetails(const RegisteredRoute& route) {
    route.displayRoute();
}

int main() {
    RegisteredRoute r1(1, "Colombo - Kandy", 120.5);

    printRouteDetails(r1);

    return 0;
}
