#pragma once
#include <filesystem>
#include <string>

struct TaskDirectories 
{
	std::filesystem::path dailyDir;
	std::filesystem::path OtherDir;
};

std::filesystem::path getRoamingAppDataDirectory();
TaskDirectories initTaskDirectory(const std::filesystem::path &roamingAppDataPath);
std::string getTodayString();
std::filesystem::path getTodayPath(const std::filesystem::path& dailyTasksDirPath);