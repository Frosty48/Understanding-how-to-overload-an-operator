//Programmer: Frosty48
//Understanding how to overload an operator




#include <string>
#include <ctime>		//obtain system date
#include <sstream>
#include "Date.h"
using namespace std;

// Default constructor
Date::Date()
{
	//Set the Date variables to the computer's date.

	time_t rawtime;
	tm OStime;

	
	localtime_s(&OStime, &rawtime);	// Get the local time
	
	month = OStime.tm_mon + 1;
	day = OStime.tm_mday;
	year = OStime.tm_year + 1900;

	description = "Today's Date";
	DetermineLeapYear();
	CalcDayOfYear();
	
}

// Constructor with parameters
Date::Date(int m, int d, int y, string desc) :
	month{ m }, day{ d }, year{ y }, description{ desc }
{	
	DetermineLeapYear();
	CalcDayOfYear();
}

// Setting the date and time 
void Date::SetDate(int m, int d, int y, string desc)
{
	month = m;
	day = d;
	year = y;
	description = desc;
	DetermineLeapYear();
	CalcDayOfYear();
}


// Gets the formatted date
string Date::GetFormattedDate() const
{
	stringstream strDate;
	strDate << description;

	string monName[12] = { "January",	"February ","March",
		"April", "May", "June", "July", "August",
		"September", "October", "November", "December" };


	strDate << ": " << monName[month - 1] << " " << day
		<< ", " << year;

	return strDate.str();
}



// Overloading the greater than operator to compare dates
bool Date::operator>(const Date& other) const
{
	if (month > other.month)
		return true;
	else if (month == other.month && day > other.day)
		return true;
	else
		return false;
}

// Overloading the less than operator to compare dates
bool Date::operator<(const Date& other) const
{
	return !(*this > other) && !(*this == other);
}


//Overloading the == operator to compare dates
bool Date::operator==(const Date& other) const
{
	return (month == other.month && day == other.day);
}


// Overloading this operator to compare dates
bool Date::operator>>(const Date& other) const
{
	if (year > other.year || (year == other.year && *this > other))
		return true;
	return false;
}


// Overloading the double less than operator
bool Date::operator<<(const Date& other) const
{
	if (year < other.year || (year == other.year && *this < other))
		return true;
	return false;
}


// Overload the + operator to compare descriptions
bool Date::operator+(const string& otherDesc) const
{
	return false; return (description == otherDesc);
}


// Calculate the day of the year
void Date::CalcDayOfYear()
{
	//set up array of days in each month
	//for non-leapyear year
	int dayCount[12] = {31,28,31,30,31,30,
		31,31,30,31,30,31};

	dayOfYear = 0;

	//add the days up to the previous month
	for(int i = 1; i < month; ++i)
	{
		dayOfYear += dayCount[i-1];

		//if adding Feb, check if leap year
		if(i == 2 && bLeap == true)
			dayOfYear += 1;
	}

	dayOfYear += day;
}

// Determine if it's a leap year
void Date::DetermineLeapYear()
{
	//A year is a leap year if it is divisible by four, 
	//unless it is a century date (i.e,  1900). 
	//If it is a century date, it is a leap year only 
	//if it is divisible by 400 (i.e., 2000).

	if(year%4 == 0 && year % 100 != 0)
		bLeap = true;
	else if(year % 400 == 0)
		bLeap = true;
	else
		bLeap = false;
}

// Using Friend function to overload the insertion operator for outputting Date objects
ostream& operator<<(ostream& os, const Date& date)
{
	os << date.GetFormattedDate();
	return os;
}
