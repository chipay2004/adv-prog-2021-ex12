#include "threads.h"


std::mutex mtx;
static int counter = 0;

void writePrimesToFile(int begin, int end, std::ofstream& file)
{
	int i = 0;
	int j = 0;
	std::string writeToFile = "";
	bool isPrime = true;

	for (i = begin; i <= end; i++)
	{

		for (j = 2; j < i && isPrime; j++)
		{
			if (i % j == 0)
			{
				isPrime = !isPrime;
			}
		}


		
		if (isPrime && i >= 2)
		{	
			mtx.lock();
			writeToFile += std::to_string(i);
			writeToFile += "\n";
			counter++;
			mtx.unlock();


		}		


		isPrime = true;
		
	}


	file << writeToFile;
}

void callWritePrimesMultipleThreads(int begin, int end, std::string filePath, int N)
{
	std::ofstream file(filePath);
	int current = (begin + end) / N;
	int count = 0;
	std::thread* callPrimes;
	
	
	if (file.is_open())
	{
		callPrimes = new std::thread[N];
		clock_t t;
		t = clock();
		for (int i = 0; i < N && begin < end; i++)
		{
			
			for (int j = 0; j < N; j++)
			{

				callPrimes[j] = std::thread(writePrimesToFile, begin, current, std::ref(file));
				begin = current + 1;
				current += begin;
				while (current > end)
				{
					current--;

				}

			}
			
			for (int j = 0; j < N; j++)
			{
				callPrimes[j].join();
			}
		}
		t = clock() - t;
		std::cout << ((float)t) / CLOCKS_PER_SEC << " seconds" << std::endl;
		file.close();
		std::cout << counter  << std::endl;
	}

}
