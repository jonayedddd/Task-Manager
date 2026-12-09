#include <iostream>
#include <string>
#include <vector>
#include <iomanip>
#include "TaskManager.h"
#include "task.h"

int main()
{
    bool test;
    test = true;

    if(test)
    {  
        TaskManager taskMang1;
        taskMang1.addTask("I", HIGH);
        taskMang1.addTask("WHAT", HIGH);
        taskMang1.addTask("DO", HIGH);
        taskMang1.displayTask();
        std::cout << "\n";
        taskMang1.deleteTask(2);
        taskMang1.displayTask();
        std::cout << "\n";
        taskMang1.completeTask(1);
        taskMang1.displayTask();
        std::cout << "\n";
    }
}

