#pragma once
#include <string>

enum Priority {
	LOW, MEDIUM, HIGH
};

class Task
{
private:
	
	unsigned int ID;
	std::string title;
	bool isComplete;
	Priority priority;

public:
	Task(unsigned int pID, std::string pTitle, Priority pPriority, bool pIsComplete);

	unsigned int getID() const;
	std::string getTitle() const;
	bool getIsComplete() const;
	Priority getPriority() const;
	std::string getIsCompleteString() const;
	std::string getPriorityString() const;
	
	void setID(unsigned int pID);
	void setIsComplete(bool pIsComplete);
	void setPriority(Priority pPriority);
	void setTitle(std::string pTitle);
	
};