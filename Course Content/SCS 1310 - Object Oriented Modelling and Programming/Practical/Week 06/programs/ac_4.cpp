#include <iostream>

using namespace std;

class Train
{
	private:
		int trainID;
	public:
		Train(int id)
		{
			cout << "Created" << endl;
			trainID = id;
		}
		~Train()
		{
			cout << "Destroyed" << endl;
		}
};

int main()
{
	Train t1(10);
}
