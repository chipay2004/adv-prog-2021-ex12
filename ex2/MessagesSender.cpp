#include "MessagesSender.h"





std::vector<std::string> MessagesSender::getUsers()
{
    return this->users;
}
MessagesSender::MessagesSender()
{
}

MessagesSender::~MessagesSender()
{
}

void MessagesSender::menu()
{
	short option = 0;
	std::thread t1(&MessagesSender::readNewLine, this);
	std::thread t2(&MessagesSender::writeToOutPut, this);

	
	//std::thread thread1;
	while (option != OPTION_FOUR)
	{

		this->printMenu();
		std::cin >> option;

		getchar();
		switch (option)
		{
			case OPTION_ONE:
			{
				system("CLS");
				this->optionOne();
				break;
			}
			case OPTION_TWO:
			{
				system("CLS");
				this->optionTwo();
				break;

			}
			case OPTION_THREE:
			{
				system("CLS");
				this->optionThree();
				break;
			}
			case OPTION_FOUR:
			{
				std::cout << "Good bye:)\n";
				break;
			}
			default:
			{
				std::cout << "Try again!\n";
				break;
			}
		}
		
	}
	t2.detach();
	t1.detach();
	
}

void MessagesSender::printMenu()
{
	std::cout << "Please enter your choice:\n1.Signin\n2.Signout\n3.Connected Users\n4.Exit\n";
}

void MessagesSender::optionOne()
{
	std::string nameToAdd;
	bool isExists = false;
	std::cout << "Please enter user name to add:";
	std::getline(std::cin, nameToAdd);

	for (int i = 0; i < this->users.size() && !isExists; i++)
	{
		if (this->users[i] == nameToAdd)
		{
			isExists = !isExists;
			std::cout << "This username already exists\n";
		}
	}
	if (!isExists)
	{
		this->users.push_back(nameToAdd);
		system("CLS");
	}


}

void MessagesSender::optionTwo()
{
	std::string nameToAdd;
	bool isExists = false;
	std::cout << "Please enter user name to remove:";
	std::getline(std::cin, nameToAdd);
	int i = 0;
	for (i = 0; i < this->users.size() && !isExists; i++)
	{	
		if (this->users[i] == nameToAdd)
		{
			isExists = !isExists;
			this->users.erase(std::remove(this->users.begin(), this->users.end(), nameToAdd), this->users.end());
		}
		
	}
	if (!isExists)
	{
		std::cout << "Try again!\nWe can't found this name\n";
		optionTwo();
	}


}

void MessagesSender::optionThree()
{
	for (int i = 0; i < this->users.size(); i++)
	{
		std::cout << i + 1 << "." << this->users[i] << "\n";
	}
}

void MessagesSender::readNewLine()
{
	std::string line;
	std::fstream file;
	
	while (1)
	{
		file.open("data.txt");
		std::unique_lock<std::mutex> locker(this->mutex, std::defer_lock);
		if (file.is_open())
		{
			while (getline(file, line))
			{
				locker.lock();
				this->messages.push(line);
				std::cout << "pushing\n";
				std::this_thread::sleep_for(std::chrono::seconds(60));
				locker.unlock();
				this->cv.notify_all();
			}
			file.close();
		}
		file.open("data.txt", std::fstream::out | std::fstream::trunc);
		if (file.is_open())
		{
			file.close();
		}
	}
}

void MessagesSender::writeToOutPut()
{

	std::string line;
	std::string toWrite = "";
	std::ofstream file;
	int j = 0, i = 0;

	std::unique_lock<std::mutex> locker(this->mutex, std::defer_lock);
	while (1)
	{
		
		
		if (!this->messages.size())
		{
			locker.lock();
			std::cout << "WAITNIG\n";
			
			this->cv.wait(locker);
			locker.unlock();
		}
		else
		{
			locker.lock();
			file.open("output.txt", std::ios_base::app);
				
			for (i = this->messages.size(); i > 0; i = this->messages.size())
			{
				line = this->messages.front();
				for (j = j; j < this->users.size(); j++)
				{
					
					file << this->users[j] << ":" << line << "\n";

				}
				j = 0;
	
				file << toWrite;
				this->messages.pop();
				std::cout << "ONE MESSAGE\n";

			}
			file.close();
			locker.unlock();


		}
	}
}

