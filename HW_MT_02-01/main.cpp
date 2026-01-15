#include <iostream>
#include <thread>
#include <mutex>
#include <atomic>

std::mutex m;

//void registrar(int & value, int count, int time, bool mode)
void registrar(std::atomic<int>& value, int count, int time, bool mode)
{
	for (int i = 0; i < count && value >= 0; i++)
	{
		std::this_thread::sleep_for(std::chrono::seconds(time));

		//std::lock_guard<std::mutex> lg(m);
		//if (value < 0) break;

		std::cout << std::this_thread::get_id() << '\t' << ((mode) ? (++value) : (--value)) << '\n';
	}
}

int main()
{
	//int value = 0;
	std::atomic<int> value = 0;

	std::thread t1(registrar, std::ref(value), 10, 1, true);
	std::thread t2(registrar, std::ref(value), 10, 2, false);

	t1.join();
	t2.join();

	return EXIT_SUCCESS;
}