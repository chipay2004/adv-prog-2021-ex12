#include <string>
#include <fstream>
#include <iostream>
#include<vector>
#include <thread>
#include<ctime>
#include <windows.h>
#include <mutex>


void writePrimesToFile(int begin, int end, std::ofstream& file);
void callWritePrimesMultipleThreads(int begin, int end, std::string filePath, int N);

