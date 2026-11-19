// Example of multiple callbacks with the same stop token

#include <iostream>
#include <thread>
#include <chrono>
#include <stop_token>
#include <atomic>

using namespace std::literals;

// Task functions with the same stop token
void func1(std::stop_token token)
{
	std::cout << "func1 thread has ID: " << std::this_thread::get_id() << "\n";
	
	// Register the callback
	std::stop_callback callback(token, []{
		// Code to execute when stopping
        // Usually runs in the invoking thread
		std::cout << "func1 ended: code run in thread with ID: ";
		std::cout << std::this_thread::get_id() << '\n';
	});
	
	while (!token.stop_requested()) {
		std::this_thread::sleep_for(1s);
	}
	
	std::cout << "func1 received stop request\n";
}

void func2(std::stop_token token)
{
	std::cout << "func2 thread has ID: " << std::this_thread::get_id() << "\n";
	
	// Register the callback
	std::stop_callback callback(token, []{
		// Code to execute when stopping
        // Usually runs in the invoking thread
		std::cout << "func2 ended: code run in thread with ID: ";
		std::cout << std::this_thread::get_id() << '\n';
	});
	
	while (!token.stop_requested()) {
		std::this_thread::sleep_for(1s);
	}
	
	std::cout << "func2 received stop request\n";
}

void func3(std::stop_token token)
{
	std::cout << "func3 thread has ID: " << std::this_thread::get_id() << "\n";
	
	// Register the callback
	std::stop_callback callback(token, []{
		// Code to execute when stopping
        // Usually runs in the invoking thread
		std::cout << "func3 ended: code run in thread with ID: ";
		std::cout << std::this_thread::get_id() << '\n';
	});
	
	while (!token.stop_requested()) {
		std::this_thread::sleep_for(1s);
	}
	
	std::cout << "func3 received stop request\n";	
}

int main()
{
	std::cout << "Main thread has ID: " << std::this_thread::get_id() << '\n';
	
	// Create a stop source object
	std::stop_source stop_src;
	
	// Start the threads
	std::thread thr1{ func1, stop_src.get_token() };
	std::thread thr2{ func2, stop_src.get_token() };
	std::thread thr3{ func3, stop_src.get_token() };
	
	std::this_thread::sleep_for(5s);
	
	// Send a cancellation request
	stop_src.request_stop();
	
	// Remember to join!
	thr1.join();
	thr2.join();
	thr3.join();
}
