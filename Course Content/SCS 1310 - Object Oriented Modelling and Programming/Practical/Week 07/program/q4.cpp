#include <iostream>
using namespace std;

class TicketManager {
private:
    static double totalRevenue;

public:
    static void addRevenue(double amount) {
        totalRevenue += amount;
    }

    static void displayTotalRevenue() {
        cout << "Total Revenue: " << totalRevenue << endl;
    }
};

double TicketManager::totalRevenue = 0.0;

int main() {
    TicketManager::addRevenue(100);
    TicketManager::addRevenue(150);
    TicketManager::addRevenue(200);
    TicketManager::addRevenue(250);

    TicketManager::displayTotalRevenue();

    return 0;
}
