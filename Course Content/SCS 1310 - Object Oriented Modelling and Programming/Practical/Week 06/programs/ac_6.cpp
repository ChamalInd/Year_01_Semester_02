#include <iostream>
using namespace std;

class Ticket
{
	public:
		Ticket()
		{
			cout << "Ticket Created" << endl;
		}

		~Ticket()
		{
			cout << "Ticket Destroyed" << endl;
		}
} tk1;

int main()
{
	Ticket tk2;
}
