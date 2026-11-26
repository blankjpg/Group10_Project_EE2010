//
// Created by anton on 14/11/2026.
//
#include <stdexcept>
#include "Date.h"
using namespace std;

Date::Date(int day, int month, int year)
    : day{day}, month{month}, year{year} {
    if (year < 1) {
        throw invalid_argument("Year has to be positive! you cant time travel");
    }
    if (month < 1 || month > 12) {
        throw invalid_argument("month must be between 1 and 12");
    }
    if (day < 1 || day > daysInMonth(month, year)) {
        throw invalid_argument("Day is out of range for that month >:( ");
    }
}


// Getters
int Date::getDay() const { return day;}
int Date::getMonth() const {return month; }
int Date::getYear() const { return year; }

//compares year first, then month, then day
bool Date::isBefore(const Date& other) const {
    if (year != other.year) return year < other.year;
    if (month != other.month) return month < other.month;
    return day < other.day;
}

//formats as DD/MM/YYYY, padding day and month to two digits
string Date::toString() const {
    string d = (day < 10 ? "0" : "") + to_string(day);
    string m = (month < 10 ? "0" : "") + std::to_string(month);
    return d + "/" + m + "/" + to_string(year);
}

// Days in each month; February has 29 in a leap year
int Date::daysInMonth(int month, int year) const {
    switch (month) {
        case 2: {
            bool leap = (year % 4 ==0 && year % 100 !=0) || (year %400 == 0);
            return leap ? 29 : 28;
        }
        case 4: case 6: case 9: case 11:
            return 30;
        default:
            return 31;
    }
}


