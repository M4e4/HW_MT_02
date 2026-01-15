#include <iostream>
#include <thread>
#include <vector>
#include <mutex>
#include <chrono>

int main()
{
	std::vector<std::thread> threads;
	std::condition_variable cv;
	std::mutex m;

	int cores = std::thread::hardware_concurrency();
	int count{};
	int order{};

	while (true)
	{
		std::cout << "Enter the number of threads (" << cores << " available): ";
		std::cin >> count;

		if (count <= cores) break;
	}

	std::cout << "# id            progress bar       time\n";

	for (int i{}; i < count; ++i)
	{
		threads.push_back(std::thread([i, &m, &cv, &order]()
			{
				int column{};

				try
				{
					srand(std::time(NULL) + i);

					std::unique_lock<std::mutex> ul(m);
					cv.wait(ul, [i, &order]() { return i == order; });

					std::cout << i + 1 << ' ' << std::this_thread::get_id() << std::endl;

					++order;

					cv.notify_all();
					ul.unlock();

					int legth{ 25 };

					auto start = std::chrono::high_resolution_clock().now();

					for (; column < legth; ++column)
					{
						std::this_thread::sleep_for(std::chrono::milliseconds(std::rand() % 500));

						std::lock_guard<std::mutex> lg(m);

						if (!(rand() % 100))throw std::exception();

						std::cout << "\033[" << i + 3 << ";" << column + 10 << "H" << char(219);
					}

					auto end = std::chrono::high_resolution_clock().now();
					auto duration = std::chrono::duration_cast<std::chrono::duration<double>>(end - start);

					std::cout << "\033[" << i + 3 << ";" << legth + 11 << "H" << duration.count();
				}
				catch (const std::exception&)
				{
					std::cout << "\033[" << i + 3 << ";" << column + 10 << "H" << "\033[31m" << char(219) << "\033[0m";
				}
			}));
	}

	for (auto& t : threads)
	{
		t.join();
		std::cout << '\n';
	}

	return EXIT_SUCCESS;
}