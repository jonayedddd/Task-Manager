#include "TaskManager.h"
#include <iostream>
#include <iomanip>
#include <fstream>
#include <sstream>
TaskManager::TaskManager() : taskID(1) 
{
	for (size_t i = 0; i < BUCKETS; i++)
	{
		bucketSize[i] = 0;
	}
}

size_t TaskManager::getBucket(unsigned int pID) const
{
	//Returns the bucket after hashing
	return pID % BUCKETS;
}

int TaskManager::findTask(unsigned int searchID)
{
	size_t bucket = getBucket(searchID);
	int index = 0;
	int foundIndex = -1;
	
	while (foundIndex == -1 && index < taskTable[bucket].size())
	{
		if (taskTable[bucket][index].getID() == searchID)
		{
			foundIndex = index;
		}
		else
		{
			index++;
		}
	}

	return foundIndex;
}

void TaskManager::updateTaskList()
{
	allTasksList.clear();
	for (size_t bucket = 0; bucket < BUCKETS; bucket++)
	{
		for (size_t index = 0; index < bucketSize[bucket]; index++)
		{
			allTasksList.push_back(taskTable[bucket][index]);
		}
	}
}

bool TaskManager::addTask(std::string pTitle, Priority pPriority)
{
	//Creates a new task using input parameters and running task ID
	//Inserts new task into the taskTable based on hash produced using task ID

	Task newTask(taskID, pTitle, pPriority, false);
	size_t bucket = getBucket(taskID);

	taskTable[bucket].push_back(newTask);
	bucketSize[bucket]++;
	taskID++;

	return true;
}


bool TaskManager::deleteTask(unsigned int pID)
{
	//Deletes a task using ID and returns true
	//returns false if ID not found
	
	int index = findTask(pID);
	if (index == -1)
	{
		return false;
	}

	size_t bucket = getBucket(pID);

	taskTable[bucket].erase(taskTable[bucket].begin() + index);
	bucketSize[bucket]--;

	return true;
}

bool TaskManager::completeTask(unsigned int pID)
{
	//Deletes a task using ID and returns true
	//returns false if ID not found

	int index = findTask(pID);
	if (index == -1)
	{
		return false;
	}

	size_t bucket = getBucket(pID);
	taskTable[bucket][index].setIsComplete(true);
	return true;
}

void TaskManager::displayTask()
{
	unsigned int serialNumber = 1;

	updateTaskList();

	std::cout << std::left <<
		std::setw(6) << "#" <<
		std::setw(20) << "Title" <<
		std::setw(10) << "Priority" <<
		std::setw(9) << "Status" << "\n";

	for (size_t index = 0; index < allTasksList.size(); index++)
	{

		std::cout << std::left <<
			std::setw(6) << serialNumber <<
			std::setw(20) << allTasksList[index].getTitle() <<
			std::setw(10) << allTasksList[index].getPriorityString() <<
			std::setw(9) << allTasksList[index].getIsCompleteString() << "\n";
		serialNumber++;
	}
	
}

unsigned int TaskManager::convertSrToID(int serialNum)
{
	updateTaskList();
	int index = serialNum - 1;
	if (index < 0 || index >= allTasksList.size())
	{
		return 0;
	}
	return allTasksList[serialNum - 1].getID();

}

bool TaskManager::saveToFile(const std::filesystem::path& filePath)
{
	std::ofstream outFile(filePath);

	if (!outFile.is_open())
	{
		std::cout << "Unable to open file: " << filePath << "\n";
		return false;
	}

	updateTaskList();

	for (size_t i = 0; i < allTasksList.size(); i++)
	{
		outFile << allTasksList[i].getID() << "|" <<
			allTasksList[i].getTitle() << "|" <<
			static_cast<int>(allTasksList[i].getPriority()) << "|" << // static cast converts enum into 0,1,2
			allTasksList[i].getIsComplete() << "\n";
	}
	outFile.close();
	return true;

}
bool TaskManager::readFromFile(const std::filesystem::path &filePath)
{


	//open file and verify if successfull
	std::ifstream inFile(filePath);

	if (!inFile.is_open())
	{
		std::cout << "Unable to open file: " << filePath << "\n";
		return false;
	}

	//reset state before loading 
	allTasksList.clear();

	for (size_t bucket = 0; bucket < BUCKETS; bucket++)
	{
		taskTable[bucket].clear();
	}

	for (size_t i = 0; i < BUCKETS; i++)
	{
		bucketSize[i] = 0;
	}

	//load
	std::string currentLine;

	while (std::getline(inFile, currentLine))
	{
		std::istringstream stringStream(currentLine); //converts currentLine to input string stream object
		std::string inIDString, inTitle, inPriorityString, inStatusString;

		std::getline(stringStream, inIDString, '|');
		std::getline(stringStream, inTitle, '|');
		std::getline(stringStream, inPriorityString, '|');
		std::getline(stringStream, inStatusString, '|');

		unsigned int inID = std::stoul(inIDString);
		int inPriorityInt = std::stoi(inPriorityString);

		if (inPriorityInt > 2 || inPriorityInt < 0)
		{
			continue;
		}
		
		Priority inPriority = static_cast<Priority>(inPriorityInt);

		Task newTask(inID, inTitle, inPriority, inStatusString == "1");

		size_t bucket = getBucket(inID);
		taskTable[bucket].push_back(newTask);
		bucketSize[bucket]++;
	}


	inFile.close();

	return true; 
}