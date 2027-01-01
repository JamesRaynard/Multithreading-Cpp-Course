// Example of std::counting_semaphore
//
#include <thread>
#include <semaphore>
#include <iostream>
#include <syncstream>
#include <vector>
#include <chrono>

int main() {
	// Semaphore has max counter 5, initial value 3
	const int nthreads{5};
	std::counting_semaphore<nthreads> sem(3);

	using namespace std::literals;

	// Threads which call acquire()
	auto worker1 = [&sem]() {
		// Avoid data races on output
		std::osyncstream sync_out(std::cout);

		//std::this_thread::sleep_for(1s);

		sync_out << "Thread " << std::this_thread::get_id();
		sync_out << " calls acquire()\n";
		auto success = sem.try_acquire_for(2s);
		
		if (success) {
			sync_out << "Thread " << std::this_thread::get_id();
			sync_out << " acquire() succeeded\n";
		}
		else {
			sync_out << "Thread " << std::this_thread::get_id();
			sync_out << " acquire() failed\n";
		}
		};

	// Threads which call release()	
	auto worker2 = [&sem]() {
		// Avoid data races on output
		std::osyncstream sync_out(std::cout);

		sync_out << "Thread " << std::this_thread::get_id();
		sync_out << " calls release()\n";
		sem.release();
		sync_out << "Thread " << std::this_thread::get_id();
		sync_out << " returns from release()\n";
		};

	// Start the threads
	std::vector<std::jthread> threads;

	for (int i = 0; i < nthreads; ++i) {
		threads.emplace_back(std::jthread(worker1));
	}

	for (int i = 0; i < nthreads; ++i) {
		threads.emplace_back(std::jthread(worker2));
		std::this_thread::sleep_for(2s);
	}
}
