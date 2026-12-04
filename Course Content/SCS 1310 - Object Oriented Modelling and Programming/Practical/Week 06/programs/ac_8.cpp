#include <iostream>

class Passenger
{
	private:
		int passengerID;
	public:
		Passenger(int id)
		{
			passengerID = id;
		}
		void display()
		{
			std::cout << passengerID << std::endl;
		}
};

int main()
{
	Passenger p1(10);
	Passenger p2(p1);

	p1.display();
	p2.display();
}
