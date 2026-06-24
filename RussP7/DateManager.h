//Programmer: Frosty48



#pragma once
#ifndef DATEMANAGER_H
#define DATEMANAGER_H

#include "Date.h"
#include <vector>

class DateManager
{
private:
    vector<Date> dates;

    // Sorting functions
    void BubbleSortByDate();
    void BubbleSortByOccurrence();

public:
    // Constructor
    DateManager();


    void ReadFile(const string& filename);
    void Menu();
    void CurrentList() const;
    void ChronoOrder();
    void OccurrenceOrder();
    void SearchDate() const;
    void SearchEvent() const;
};

#endif