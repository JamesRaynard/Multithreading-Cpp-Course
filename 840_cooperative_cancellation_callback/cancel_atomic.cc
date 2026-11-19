// Example of cancelling an std::thread using atomic<bool>

#include <iostream>
#include <thread>
#include <chrono>
#include <atomic>

void guess(int target, const std::atomic<bool>& stop_requested)
{
	int input{0};
	
	std::cout << "You have 10 seconds to guess the secret number!\n";
	
	while (input != target) {
		std::cout << "Enter your guess: ";
		std::cin >> input;
		
		if (stop_requested) {
			std::cout << "Sorry, you have taken too long!\n";
			return;
		}
	}
	
	std::cout << "Correct! The secret number is " << input << '\n';
}

int main()
{
	// Start the thread
	std::atomic<bool> stop_requested = false;
	std::thread guessing{ guess, 42, std::ref(stop_requested) };

	using namespace std::literals;
	std::this_thread::sleep_for(10s);
	
	// Cancel the thread
	stop_requested = true;
	
	// Remember to join!
	guessing.join();
}
