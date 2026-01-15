#include <iostream>
#include <mutex>

class Data
{
public:
	Data(int data) : data(data) {}
	std::mutex m;
	int data;
};

void swap1(Data& a, Data& b)
{
	if (&a == &b) return;

	a.m.lock();
	b.m.lock();

	std::swap(a.data, b.data);

	a.m.unlock();
	b.m.unlock();
}

void swap2(Data& a, Data& b)
{
	if (&a == &b) return;

	std::scoped_lock sl(a.m, b.m);

	std::swap(a.data, b.data);
}

void swap3(Data& a, Data& b)
{
	if (&a == &b) return;

	std::unique_lock ula(a.m, std::defer_lock);
	std::unique_lock ulb(b.m, std::defer_lock);

	std::lock(ula, ulb);

	std::swap(a.data, b.data);
}

int main()
{
	

	return EXIT_SUCCESS;
}