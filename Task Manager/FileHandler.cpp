
#include "FileHandler.h"
#include <cstdlib>
#include <algorithm>
#include <ctime>

std::filesystem::path getRoamingAppDataDirectory()
{
	//Returs the file path of the Roaming Application Data Folder
	//The folder stores user specific data/files created, preferences, app-settings, etc

	const char* path;
	
	#pragma warning(push) //stores current state of compiler warnings settings in the stack
	#pragma warning(disable : 4996) //Tells compiler to ignore error 4996 thrown by getenv
	path = std::getenv("APPDATA");
	#pragma warning(pop) //restores the compiler warnings settings from the stack

	if (path)
	{
		return std::filesystem::path(path) / "TaskManager";
	}

	return std::filesystem::current_path() / "TaskManager";
}	


TaskDirectories initTaskDirectory(const std::filesystem::path &roamingAppDataPath)
{
	TaskDirectories taskDirectories;
	taskDirectories.dailyDir = roamingAppDataPath / "Daily_tasks";
	taskDirectories.OtherDir = roamingAppDataPath / "Other_Tasks";
	std::filesystem::create_directories(taskDirectories.dailyDir);
	std::filesystem::create_directories(taskDirectories.OtherDir);


	return taskDirectories;
}

std::string getTodayString()
{
	std::time_t currentUnix = std::time(nullptr); //Gets Unix timestamp
	std::tm timeStruct{}; //0 initialises tm struct
	localtime_s(&timeStruct, &currentUnix); //Fills tm struct according to unix timestamp
	char todayString[16]; //Char array to store todayString
	std::strftime(todayString, sizeof(todayString), "%a_%d_%b_%Y", &timeStruct); //Formats todayString according to tm struct
	return todayString; //Converts to string and returns
}

std::filesystem::path getTodayPath(const std::filesystem::path& dailyTasksDirPath)
{
	std::string todayString = getTodayString();
	todayString += ".txt";

	return (dailyTasksDirPath / todayString);
}