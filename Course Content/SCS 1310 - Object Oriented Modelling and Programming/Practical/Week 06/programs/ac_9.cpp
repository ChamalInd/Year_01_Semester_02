#include <iostream>

using namespace std;

class RouteData
{
	private:
		int routeID;
		int* passengerCount;
	public:
		RouteData(int id, int count)
		{
			routeID = id;
			passengerCount = new int(count);
		}

		RouteData(RouteData& other)
		{
			routeID = other.routeID;
			passengerCount = new int(*other.passengerCount);
		}

		~RouteData()
		{
			delete passengerCount;
		}

		void display()
		{
			cout << routeID << " " << *passengerCount << endl;
		}
};

int main()
{
	RouteData r1(101, 500);
	RouteData r2(r1);
	r1.display();
	r2.display();
}
