#include "task.h"
#include "TaskManager.h"
#include "FileHandler.h"
#include <iostream>
#include <string>
#include <vector>
#include <iomanip>
#include <cstdlib>
#include <algorithm>
#include <ctime>
#include <fstream>
#include <sstream>


int main()
{
    bool test;
    test = true;

    if(test)
    {  
        TaskManager taskMang1;
       
       

        std::filesystem::path roamingAppDataPath = getRoamingAppDataDirectory();
        TaskDirectories taskDirectories = initTaskDirectory(roamingAppDataPath);
        taskMang1.readFromFile(taskDirectories.OtherDir / "all.txt");
        taskMang1.displayTask();
        std::cout << "\n";

    }
}

