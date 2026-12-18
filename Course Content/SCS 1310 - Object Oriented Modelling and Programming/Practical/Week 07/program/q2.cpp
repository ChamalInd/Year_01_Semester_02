#include <iostream>
#include <string>
using namespace std;

class Passenger {
private:
    int passengerID;
    string passengerName;
    static int totalPassengers;

public:
    Passenger(int id, string name) {
        passengerID = id;
        passengerName = name;
        totalPassengers++;
    }

    void displayDetails() {
        cout << "Passenger ID: " << passengerID << endl;
        cout << "Passenger Name: " << passengerName << endl;
    }

    static void displayTotalPassengers() {
        cout << "Total Passengers: " << totalPassengers << endl;
    }
};

int Passenger::totalPassengers = 0;

int main() {
    Passenger p1(101, "Kamal");
    Passenger p2(102, "Nimal");
    Passenger p3(103, "Sunil");

    p1.displayDetails();
    p2.displayDetails();
    p3.displayDetails();

    Passenger::displayTotalPassengers();

    return 0;
}
