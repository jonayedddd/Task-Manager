#include "Task.h"


Task::Task(unsigned int pID, std::string pTitle, Priority pPriority, bool pIsComplete)
	: ID(pID), title(pTitle), priority(pPriority), isComplete(pIsComplete){}

unsigned int Task::getID() const
{ 
	return ID;
}

std::string Task::getTitle() const
{
	return title;
}

bool Task::getIsComplete() const
{
	return isComplete;
}

Priority Task::getPriority() const
{
	return priority;
}

std::string Task::getIsCompleteString() const
{
	switch (isComplete)
	{
		case true:
			return "Complete";
			break;
		case false:
			return "Pending";
			break;
	}

	return "Unknown";
}


std::string Task::getPriorityString() const
{
	switch(priority)
	{
		case LOW: 
			return "Low";
			break;
		case MEDIUM:
			return "Medium";
			break;
		case HIGH:
			return "High";
			break;
	}

	return "Unknown";
}

void Task::setID(unsigned int pID)
{
	ID = pID;
}

void Task::setIsComplete(bool pIsComplete)
{
	isComplete = pIsComplete;
}

void Task::setPriority(Priority pPriority)
{
	priority = pPriority;
}

void Task::setTitle(std::string pTitle)
{
	title = pTitle;
}


