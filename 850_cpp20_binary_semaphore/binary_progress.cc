// Simulation of a program which performs a download
// Rewritten to use a binary semaphore
//
// One thread featches the data
// Another thread displays a progress bar
// A third thread processes the data when the download is complete
#include <iostream>
#include <thread>
#include <chrono>
#include <semaphore>

using namespace std::literals;

// Shared variable for the data being fetched
std::string sdata;

// bools to communicate between the threads
bool update_progress{ false };
bool completed{ false };

// The binary semaphores
std::binary_semaphore data_sem(0), completed_sem(0);

// Data fetching thread
void fetch_data() {
	for (int i = 0; i < 5; ++i) {
		std::cout << "Fetcher thread waiting for data...\n";
		std::this_thread::sleep_for(2s);
		
		// Update sdata, then notify the progress bar thread
		sdata += "Block " + std::to_string(i+1);
		std::cout << "Fetched sdata: " << sdata << '\n';
		update_progress = true;
		data_sem.release();
	}
	
	std::cout << "Fetch sdata has ended\n";

	// Notify the processing thread
	completed = true;
	completed_sem.release();
}

// Progress bar thread
void progress_bar() {
	size_t len{0};
	
	while (true) {
		std::cout << "Progress bar thread waiting for data...\n";
		
		// Wait until there is some new data to display
		data_sem.acquire();
		
		// Wake up and use the new value
		len = sdata.size();
		
		// Set our flag back to false
		update_progress = false;
		//data_sem.release();
		
		std::cout << "Received " << len << " bytes so far\n";
		
		// Terminate when the download has finished
		
		// Use try_acquire_for() to avoid blocking the processing thread
		if (completed) {
			std::cout << "Progress bar thread has ended\n";
			break;
		}
		
		std::this_thread::sleep_for(200ms);
	}
}

void process_data() {
	std::this_thread::sleep_for(200ms);
	std::cout << "Processing thread waiting for data...\n";
	
	// Wait until the download is complete
	completed_sem.acquire();   // Acquire lock
	
	std::cout << "Processing sdata: " << sdata << std::endl;

	// Process the data...
}

int main() {
	// Start the threads
	std::jthread fetch{ fetch_data };
	std::jthread prog{ progress_bar };
	std::jthread proc{ process_data };
}