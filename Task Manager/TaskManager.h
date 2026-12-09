#pragma once
#include <string>
#include <vector>
#include "Task.h"

class TaskManager
{
private:
	static const int BUCKETS = 10;

	std::vector<Task> taskTable[BUCKETS];
	unsigned int bucketSize[BUCKETS];

	unsigned int taskID;

	size_t getBucket(unsigned int pID) const;
	int findTask(unsigned int searchID);
	
public:
	TaskManager();
	
	bool addTask(std::string pTitle, Priority pPriority);
	bool deleteTask(unsigned int pID);
	bool completeTask(unsigned int pID);
	void displayTask();
};