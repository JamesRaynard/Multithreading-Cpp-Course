// Condition variable example
// Rewritten to use std::binary_semaphore
//
// The reader thread waits for a notification
// The writer thread modifies the shared variable "sdata"
// The writer thread sends a notification
// The reader thread receives the notification and resumes
// The reader thread uses the new value of "sdata"
#include <iostream>
#include <thread>
#include <semaphore>
#include <string>
#include <chrono>

using namespace std::literals;

// The shared data
std::string sdata{"Empty"};

// The "condition variable"
std::binary_semaphore sem{0};

// Waiting thread
void reader() {
	// Lock the mutex
	std::cout << "Reader thread calling acquire()\n";
	
	// Call acquire()
	// This will make the thread sleep until another thread calls release()
	std::cout << "Reader thread sleeping...\n";
	sem.acquire();
	
	// We have succeeded in decrementing the counter
	std::cout << "Reader thread wakes up\n";
	
	// Display the new value of the string
	std::cout << "Data is \"" << sdata << "\"\n";
}

// Modifying thread
void writer() {
	std::cout << "Writer thread starts" << std::endl;
	
	// Pretend to be busy...
	std::this_thread::sleep_for(2s);
		
	// Modify the string
	std::cout << "Writer thread modifying data...\n";
	sdata = "Populated";
	
	// Call release() to increment the counter
	std::cout << "Writer thread calls release()\n";
	sem.release();
}

int main() {
	// Display the initial value of the string
	std::cout << "Data is \"" << sdata << "\"\n";
	
	// Start the threads
	std::jthread rdr{ reader };
	std::jthread wrtr{ writer };
}