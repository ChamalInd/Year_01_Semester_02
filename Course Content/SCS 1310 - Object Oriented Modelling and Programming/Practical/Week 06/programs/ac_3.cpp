class Ticket
{
	private:
		int ticketID;
		double ticketFare;
	public:
		Ticket(int id, double fare);
};

Ticket::Ticket(int id, double fare) : ticketID(id), ticketFare(fare) {}

int main()
{

}
