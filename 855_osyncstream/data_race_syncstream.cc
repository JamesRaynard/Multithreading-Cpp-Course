// std::osyncstream synchronizes output from 
// different threads. Prevents "scrambling"
#include <thread>
#include <iostream>
#include <syncstream>

// Thread function
void print(const std::string &str)
{
	// Create a local object in the thread function
	std::osyncstream sync_out(std::cout);
	
	// A very artificial way to display a string!
	for (int i = 0; i < 5; ++i) {
		 sync_out << str[0] << str[1] << str[2] << std::endl;
	}
}

int main()
{
	std::jthread thr1(print, "abc");
	std::jthread thr2(print, "def");
	std::jthread thr3(print, "xyz");
}