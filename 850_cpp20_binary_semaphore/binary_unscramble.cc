// "Unscramble" program rewritten to use a binary semaphore
#include <iostream>
#include <semaphore>
#include <thread>
#include <chrono>
#include <string>

using namespace std::literals;

// Global binary_semaphore object
// Initialize the counter to 1
std::binary_semaphore sem{1};

void task(const std::string& str) {
    for (int i = 0; i < 5; ++i) {
        // "Lock" before the critical section
		sem.acquire();

		// Start of critical section
        std::cout << str[0] << str[1] << str[2] << std::endl;
		// End of critical section
		
        // Commenting out the next line will deadlock the program
		// "Unlock" after the critical section
		sem.release();
        std::this_thread::sleep_for(50ms);
    }
}

int main() {
	// Start the threads
	std::jthread abc{ task, "abc" };
	std::jthread def{ task, "def" };
	std::jthread xyz{ task, "xyz" };
}