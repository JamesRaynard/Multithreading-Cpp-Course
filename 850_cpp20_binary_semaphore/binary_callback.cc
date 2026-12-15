// Binary semaphore with callback
// release() is called in a different thread from acquire()
#include <iostream>
#include <chrono>
#include <stop_token>
#include <thread>
#include <semaphore>

using namespace std::literals;

void sleeper(std::stop_token token) {
	std::cout << "Creating semaphore in thread: " << std::this_thread::get_id() << "\n";
	std::binary_semaphore sem{0};

	// Register a callback
	// This will call release() in the main thread
	std::stop_callback cb{token, [&sem] {
		std::cout << "Releasing semaphore in thread " << std::this_thread::get_id() << "\n";
		sem.release();
		}};
		
	// Wait for another thread to call release()
	std::cout << "Acquiring semaphore in thread " << std::this_thread::get_id() << "\n";
	bool acquired = sem.try_acquire_for(10s);
	std::cout << "acquire() " << (acquired ? "succeeded" : "failed") << '\n';
	std::cout << "Sleeper wakes up\n";
}

int main() {
	std::cout << "Main thread has ID: " << std::this_thread::get_id() << "\n";
	std::cout << "Calling sleep_for()\n";
	
	// Start the thread
	std::jthread slpr(sleeper);
	std::this_thread::sleep_for(2s);
	
	slpr.request_stop();
}