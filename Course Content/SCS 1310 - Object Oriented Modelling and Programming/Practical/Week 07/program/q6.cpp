#include <iostream>
#include <string>
using namespace std;

class PassengerProfile {
private:
    int passengerID;
    string passengerName;
    string destination;
public:
    PassengerProfile(int passengerID, string passengerName,
                     string destination) {
        this->passengerID = passengerID;
        this->passengerName = passengerName;
        this->destination = destination;
    }

    void updateProfile(int passengerID, string passengerName,
                       string destination) {
        this->passengerID = passengerID;
        this->passengerName = passengerName;
        this->destination = destination;
    }

    void displayProfile() {
        cout << "Passenger ID: " << passengerID << endl;
        cout << "Passenger Name: " << passengerName << endl;
        cout << "Destination: " << destination << endl;
    }
};

int main() {
    PassengerProfile p1(101, "Kamal", "Colombo");

    cout << "Original Profile:" << endl;
    p1.displayProfile();

    cout << "\nUpdated Profile:" << endl;
    p1.updateProfile(102, "Nimal", "Kandy");
    p1.displayProfile();

    return 0;
}
