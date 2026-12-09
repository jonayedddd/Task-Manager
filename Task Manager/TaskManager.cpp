#include <iostream>
#include <iomanip>
#include "TaskManager.h"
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

	std::cout << std::left <<
		std::setw(6) << "#" <<
		std::setw(20) << "Title" <<
		std::setw(10) << "Priority" <<
		std::setw(9) << "Status" << "\n";

	for (size_t bucket = 0; bucket < BUCKETS; bucket++)
	{
		for (size_t index = 0; index < bucketSize[bucket]; index++)
		{

			std::cout << std::left <<
				std::setw(6) << serialNumber <<
				std::setw(20) << taskTable[bucket][index].getTitle() <<
				std::setw(10) << taskTable[bucket][index].getPriorityString() <<
				std::setw(9) << taskTable[bucket][index].getIsCompleteString() << "\n";
			serialNumber++;
		}
	}

}