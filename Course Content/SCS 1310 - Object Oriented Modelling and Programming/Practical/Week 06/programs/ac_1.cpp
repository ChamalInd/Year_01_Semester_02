#include <iostream>
#include <string>

using namespace std;

class Passenger
{
	private:
		int passengerID;
		string name;
	public:
		Passenger() : passengerID(0), name("Unknown") {}

		void display()
		{
			cout << passengerID << " " << name << endl;
		}
};

int main()
{
	Passenger p1;
	p1.display();
}
