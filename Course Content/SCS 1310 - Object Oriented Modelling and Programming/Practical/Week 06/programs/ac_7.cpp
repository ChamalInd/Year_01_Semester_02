#include <iostream>
using namespace std;

class PassengerQueue
{
	private:
		int* queue;
		int size;
	public:
		PassengerQueue(int s) : size(s)
		{
			queue = new int[s]{0};
		}

		~PassengerQueue()
		{
			delete[] queue;
		}

		void display()
		{
			for (int i = 0; i < size; i++)
			{
				cout << queue[i] << endl;
			}
		}
};

int main()
{
	PassengerQueue pq1(10);
	pq1.display();
}
