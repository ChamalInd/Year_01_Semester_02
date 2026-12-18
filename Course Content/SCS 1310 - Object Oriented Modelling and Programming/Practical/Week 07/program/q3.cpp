#include <iostream>
using namespace std;

void recordPassengerEntry() {
    static int entryCount = 0;

    entryCount++;

    cout << "Passenger Entries: " << entryCount << endl;
}

int main() {
    recordPassengerEntry();
    recordPassengerEntry();
    recordPassengerEntry();
    recordPassengerEntry();
    recordPassengerEntry();

    return 0;
}
