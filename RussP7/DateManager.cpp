//Programmer: Frosty48


#include "DateManager.h"
#include <fstream>
#include <algorithm>
#include <iostream>
#include <cstdio>
using namespace std;


//Default Constructor
DateManager::DateManager() {}

//Bubble sort by date
void DateManager::BubbleSortByDate()
{
    int n = dates.size();
    for (int i = 0; i < n - 1; ++i)
    {
        for (int j = 0; j < n - i - 1; ++j)
        {
            if (dates[j] > dates[j + 1])
            {
                swap(dates[j], dates[j + 1]);
            }
        }
    }

}

//Bubble sort occurrence
void DateManager::BubbleSortByOccurrence()
{

    int n = dates.size();
    for (int i = 0; i < n - 1; ++i)
    {
        for (int j = 0; j < n - i - 1; ++j)
        {
            if (dates[j].GetDayOfYear() > dates[j + 1].GetDayOfYear())
            {
                swap(dates[j], dates[j + 1]);
            }
        }
    }
}



void DateManager::ReadFile(const string& filename)
{
    ifstream file(filename);
    if (!file.is_open())
    {
        cerr << "Error: Could not open file " << filename << endl;
        return;
    }

    string line;
    while (getline(file, line))
    {
        // Find the position of the last colon in the line
        size_t lastColonPos = line.find_last_of(':');
        if (lastColonPos == string::npos)
        {
            cerr << "Error: Invalid line format: " << line << endl;
            continue; // Skip to the next line
        }

        // Extract the description and date string from the line
        string desc = line.substr(0, lastColonPos);
        string dateStr = line.substr(lastColonPos + 1);

        // Trimming the whitespaces from the description and date string
        desc.erase(0, desc.find_first_not_of(" \t"));
        desc.erase(desc.find_last_not_of(" \t") + 1);
        dateStr.erase(0, dateStr.find_first_not_of(" \t"));
        dateStr.erase(dateStr.find_last_not_of(" \t") + 1);

        //// Output for debugging
        //cout << "Description: " << desc << endl;
        //cout << "Date string: " << dateStr << endl;

        // Parse the date components using sscanf_s
        int month, day, year;
        char monthStr[20]; // Array to hold month string
        if (sscanf_s(dateStr.c_str(), "%s %d, %d", monthStr, (unsigned)_countof(monthStr), &day, &year) == 3)
        {
            // Converting all the month strings to lowercase
            for (char& c : monthStr)
            {
                c = tolower(c);
            }

            // Determining the month number based on the month string
            // Switch statement could've worked, but I couldn't make it work
           
            
            // I am forcing the the code to convert the month to a numerical value
            //The strcmp looks at the Lexicographical sequence-> each number has a numerical value and strcmp looks at that number           
            if (strcmp(monthStr, "january") == 0) month = 1;
            else if (strcmp(monthStr, "february") == 0) month = 2;
            else if (strcmp(monthStr, "march") == 0) month = 3;
            else if (strcmp(monthStr, "april") == 0) month = 4;//if the numerical value is equal to 0 it means that monthStr matches that month and  we assign that variable 'month'  a value
            else if (strcmp(monthStr, "may") == 0) month = 5;
            else if (strcmp(monthStr, "june") == 0) month = 6;
            else if (strcmp(monthStr, "july") == 0) month = 7;
            else if (strcmp(monthStr, "august") == 0) month = 8;
            else if (strcmp(monthStr, "september") == 0) month = 9;
            else if (strcmp(monthStr, "october") == 0) month = 10;
            else if (strcmp(monthStr, "november") == 0) month = 11;
            else if (strcmp(monthStr, "december") == 0) month = 12;
            else
            {
                cerr << "Error: Invalid month string: " << monthStr << endl;//Helps debugging to see what the issue is.
                continue; // Skip to the next line.
            }
        }
        else
        {
            cerr << "Error: Failed to parse date components from the string: " << dateStr << endl;
            continue; // Skips to next line
        }

        // Debugging
        //cout << "Date components: " << month << " " << day << ", " << year << endl;//shows which month  is having an issue

        // Create a Date object and add it to the dates vector
        dates.emplace_back(month, day, year, desc);
    }
    file.close();
}



// Display the menu options
void DateManager::Menu()
{
    int choice;
    do
    {
        cout << "\n\nMenu:\n"
            << "1. Show the current list of dates\n"
            << "2. Search the list for a specific date\n"
            << "3. Search the list for a specific event\n"
            << "4. Sort and show the dates in chronological order\n"
            << "5. Sort and show the dates based on occurrence in the year\n"
            << "6. Exit\n"
            << "Enter your choice: ";
        cin >> choice;

        switch (choice)
        {
        case 1:
            CurrentList();
            break;
        case 2:
            SearchDate();
            break;
        case 3:
            SearchEvent();
            break;
        case 4:
            ChronoOrder();
            break;
        case 5:
            OccurrenceOrder();
            break;
        case 6:
            cout << "Exiting...\n";
            break;
        default:
            cout << "Invalid choice. Please enter again.\n";
        }

    } while (choice != 6);
}


// Shows the current list at hand
void DateManager::CurrentList() const
{

    cout << "Current list of dates:\n";
    for (const auto& date : dates)
    {
        cout << date.GetFormattedDate() << endl;
    }
}



// Sort and display dates in chronological order
void DateManager::ChronoOrder()
{
    cout << "Dates in chronological order:\n";
    sort(dates.begin(), dates.end(), [](const Date& a, const Date& b) {
        return a < b;
        });

    for (const auto& date : dates)
    {
        cout << date.GetFormattedDate() << endl;
    }
}


// Orders the list in occurrence of the yeare
void DateManager::OccurrenceOrder()
{
    cout << "Dates based on occurrence in the year:\n";
    sort(dates.begin(), dates.end(), [](const Date& a, const Date& b) {
        return a.GetDayOfYear() < b.GetDayOfYear();
        });

    for (const auto& date : dates)
    {
        cout << date.GetFormattedDate() << endl;
    }
}


// Searches for a specific date in the list
void DateManager::SearchDate() const
{
    int month, day;
    cout << "Enter the month and day (MM DD): ";
    cin >> month >> day;

   cout << "Matching dates:\n";
    for (const auto& date : dates)
    {
        if (date.GetMonth() == month && date.GetDay() == day)
        {
            cout << date.GetFormattedDate() << endl;
        }
    }
}


// Searches for a specific event in the list
void DateManager::SearchEvent() const
{

    string keyword;
    cout << "Enter a keyword to search for: ";
    cin >> keyword;

    cout << "Matching events:\n";
    for (const auto& date : dates)
    {
        if (date + keyword)
        {
            cout << date.GetFormattedDate() << endl;
        }
    }
}
