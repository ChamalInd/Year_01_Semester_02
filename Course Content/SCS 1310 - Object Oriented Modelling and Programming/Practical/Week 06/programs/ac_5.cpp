#include <iostream> 
using namespace std;

class Bus 
{
	public:
		Bus()
		{
			cout<<"Bus Created"<<endl;
		}
		~Bus()
		{
			cout<<"Bus Destroyed"<<endl;
		}
};

int main()
{
	Bus b1;
	{
		Bus b2;
	}
	cout<<"End of Main"<<endl;
}
