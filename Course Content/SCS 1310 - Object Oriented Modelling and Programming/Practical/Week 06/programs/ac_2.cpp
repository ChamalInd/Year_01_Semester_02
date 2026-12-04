#include <iostream>
#include <string>

using namespace std;

class Route
{
	private:
		int routeID;
		string routeName;
		double distance;
	public:
		Route(int id, string n, double d) : routeID(id), routeName(n), distance(d) {}
		void display()
		{
			cout << routeID << " " << routeName << " " << distance << endl;
		}
};

int main()
{
	Route r1(100, "Colombo-Kandy", 115.5);
	Route r2(200, "Colombo-Galle", 119.2);
	Route r3(300, "Kandy-Jaffna", 275.4);

	r1.display();
	r2.display();
	r3.display();
}
