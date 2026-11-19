// Example of cancelling an std::jthread with callback
// (Code which is executed when the cancellation is requested)

#include <iostream>
#include <thread>
#include <chrono>
#include <stop_token>
#include <atomic>

using namespace std::literals;

// Task function with stop token as argument
void guess(std::stop_token token)
{
	int input{0};
	
	std::cout << "Guess thread has ID: " << std::this_thread::get_id() << "\n\n";
	std::cout << "Guess the secret number!\n";
	
	// Flag to check whether to stop
	std::atomic<bool> finished{ false };
	
	// If the stop request has already been received,
	// the callback code will be executed in this thread
	// std::this_thread::sleep_for(11s);

	// Register the callback
	std::stop_callback callback(token, [&finished, &input]{
		// Code to execute when stopping
        // Usually runs in the invoking thread
		std::cout << "\nCallback run in thread with ID: " << std::this_thread::get_id() << '\n';
		std::cout << "The user took too long!" << '\n';
		std::cout << "The user's last guess was " << input << '\n';
		finished = true;
	});
		
	while (! finished) {
		std::cout << "Enter your guess: ";
		std::cin >> input;
	
		if (input == 42) {
			std::cout << "Correct! The secret number was " << input << '\n';
			return;
		}
	}
}

int main()
{
	std::cout << "Main thread has ID: " << std::this_thread::get_id() << '\n';
	
	// Start the thread
	std::jthread guessing{ guess };
	
	std::this_thread::sleep_for(10s);
	
	// Send a cancellation request
	guessing.request_stop();
}
