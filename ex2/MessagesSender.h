#pragma once
#include <thread>
#include <iostream>
#include <chrono>
#include <mutex>
#include <vector>
#include <string>
#include <queue>          // std::queue
#include <fstream> 



#define OPTION_ONE 1
#define OPTION_TWO 2
#define OPTION_THREE 3
#define OPTION_FOUR 4
#define OPTION_FIVE 5
#define OPTION_SIX 6

class MessagesSender
{
public:
	MessagesSender();
	~MessagesSender();
	void menu();
	void printMenu();
	void optionOne();
	void optionTwo();
	void optionThree();
	void readNewLine();
	void writeToOutPut();
	std::vector<std::string> getUsers();
	//void setUsers(const std::vector<std::string> users);

private:
	std::vector<std::string> users;
	std::queue<std::string> messages;
	std::mutex mutex;
	std::condition_variable cv;
};