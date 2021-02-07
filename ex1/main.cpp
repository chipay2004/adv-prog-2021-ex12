#include "threads.h"
#include <thread>
#include <iostream>
#include <chrono>
#include <mutex>

/* */

int main()
{

	callWritePrimesMultipleThreads(0, 100, "primes2.txt", 45);

	system("pause");
	return 0;
}