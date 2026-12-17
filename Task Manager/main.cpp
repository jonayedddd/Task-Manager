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

bool selectionWithinLimits(std::string inputString, std::string start, std::string end)
{
    return ((inputString >= start) && (inputString <= end));
}


int main()
{
    bool test;
    test = false;

    std::string welcomeMessage =
        "----------------------------------------------------------------------\n"
        "                           Welcome to [     ]                         \n"
        "----------------------------------------------------------------------\n\n\n";
    
    std::string enquireDirectoryMessage =
        "Which directory would you like to open?\n"
        "1: Daily Tasks\n"
        "2: Other Tasks\n\n";
        
    std::string selectionMessage =  "Enter your selection: ";

    std::string invalidSelctionMessage = "Invalid Selection. Try Again\n";

    std::string menuMessage =
        "Main Menu\n"
        "1: Display Tasks\n"
        "2: Add Task\n"
        "3: Mark as Complete\n"
        "4: Delete Task\n"
        "5: Close File\n"
        "6: Exit []\n\n";


    if(test)
    {  
        TaskManager taskMang1;
       
       

        std::filesystem::path roamingAppDataPath = getRoamingAppDataDirectory();
        TaskDirectories taskDirectories = initTaskDirectory(roamingAppDataPath);
        taskMang1.readFromFile(taskDirectories.OtherDir / "all.txt");
        taskMang1.displayTask();
        std::cout << "\n";

        taskMang1.saveToFile(getTodayPath(taskDirectories.dailyDir));

    }
    else 
    {
        TaskManager taskMang1;

        std::cout << welcomeMessage;
        bool stop = false;
        bool displayDirectoriesMessage = true;
        int input; 
        std::string inputString;
        int option = 1;
        std::string taskTitle;
        std::string priorityString;

        std::filesystem::path roamingAppDataPath = getRoamingAppDataDirectory();
        TaskDirectories taskDirectories = initTaskDirectory(roamingAppDataPath);

        while (!stop)
        {
            if (displayDirectoriesMessage)
            {
                std::cout << enquireDirectoryMessage << selectionMessage;
                std::cin >> input;
                std::cout << "\n";

                switch(input)
                {
                    case 1:
                        taskMang1.readFromFile(getTodayPath(taskDirectories.dailyDir));
                        std::cout << getTodayString() << "\n\n";
                        displayDirectoriesMessage = false;
                        break;
                    case 2:
                        std::cout << "Under construction: Will display files to open within other Tasks\n";
                        displayDirectoriesMessage = false;
                        break;
                    default:
                        std::cout << invalidSelctionMessage;
                        continue;
                }
                taskMang1.displayTask();    
                std::cout << "\n";
            }

            std::cout << menuMessage << selectionMessage;
            std::cin >> input;
            std::cout << "\n";

            switch (input)
            {
            case 1:
                taskMang1.displayTask();
                std::cout << "\n";
                break;
            case 2:
                std::cout << "Enter Task Title: ";
                std::cin.ignore(100000, '\n');
                std::getline(std::cin, taskTitle);
                
                while (true)
                {
                    std::cout << "Select Priority:\n"
                        << "1: Low\n"
                        << "2: Medium\n"
                        << "3: High\n\n"
                        << selectionMessage;
                    
                    std::cin >> priorityString;
                    std::cout << "\n\n";

                    if(selectionWithinLimits(priorityString, "1", "3"))
                    {
                        break;
                    }
                    else 
                    {
                        std::cout << invalidSelctionMessage << "\n";
                    }
                }
                taskMang1.addTask(taskTitle, static_cast<Priority>(std::stoi(priorityString)));
                taskMang1.displayTask();
                std::cout << "\n";

                break;

            case 3: 
                while (true)
                {
                    std::cout << "Enter SR of task to complete: ";
                    if (!(std::cin >> input))
                    {
                        std::cout << invalidSelctionMessage << "\n";

                        std::cin.clear();
                        std::cin.ignore(100000, '\n');
                        continue;
                    }
                    else
                    {
                        unsigned int ID = taskMang1.convertSrToID(input);
                        if (ID == 0)
                        {
                            std::cout << invalidSelctionMessage << "\n";
                            continue;
                        }
                        else 
                        {
                            taskMang1.completeTask(ID);
                            taskMang1.displayTask();
                            std::cout << "\n";
                            break;
                        }

                    }
                }
                break;
            case 4:
                while (true)
                {
                    std::cout << "Enter SR of task to delete: ";
                    if (!(std::cin >> input))
                    {
                        std::cout << invalidSelctionMessage << "\n";

                        std::cin.clear();
                        std::cin.ignore(100000, '\n');
                        continue;
                    }
                    else
                    {
                        unsigned int ID = taskMang1.convertSrToID(input);
                        if (ID == 0)
                        {
                            std::cout << invalidSelctionMessage << "\n";
                            continue;
                        }
                        else
                        {
                            taskMang1.deleteTask(ID);
                            taskMang1.displayTask();
                            std::cout << "\n";
                            break;
                        }

                    }
                }
                break;
            default:
                std::cout << invalidSelctionMessage << "\n";
            }
            






        }
    }


}

