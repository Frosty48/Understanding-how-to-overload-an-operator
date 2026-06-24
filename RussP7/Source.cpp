//Programmer: Frosty48
#include "DateManager.h"

int main()
{
    DateManager manager;
    manager.ReadFile("Dates.txt");
    manager.Menu();
    return 0;
}