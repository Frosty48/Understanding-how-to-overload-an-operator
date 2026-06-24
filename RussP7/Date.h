//Programmer: Frosty48



#ifndef DATE_H
#define DATE_H

#include <string>
#include <ctime>
#include <sstream>
using namespace std;

class Date
{
private:
	int month{1}, day{1}, year{1900};
	string description;
	int dayOfYear{1};
	bool bLeap{false};
	void CalcDayOfYear();
	void DetermineLeapYear();

public:
	Date();
	Date(int month, int day, int year, string description);
	void SetDate(int month, int day, int year, string description);
	void SetDesc(string d) { description = d; }

	string GetFormattedDate() const;
	int GetDayOfYear()const { return dayOfYear; }
	int GetYear()const { return year; }
	int GetMonth()const { return month; }
	int GetDay()const { return day; }
	bool IsLeapYear()const { return bLeap; }

	//overloading the operators
	bool operator>(const Date& other) const;
	bool operator<(const Date& other) const;
	bool operator==(const Date& other) const;
	bool operator>>(const Date& other) const;
	bool operator<<(const Date& other) const;
	bool operator+(const string& otherDesc) const;
	friend ostream& operator<<(ostream& os, const Date& date);//lets << see private operators
};
ostream& operator<<(ostream& os, const Date& date);
#endif

