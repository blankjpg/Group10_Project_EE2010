//
// Created by anton on 14/11/2026.
//

#ifndef DATE_H
#define DATE_H

#include <string>

//date basically represents the calender date used for the product expiry dates
class Date {
public:
    // Constructor:validates the date
    Date(int day, int month, int year);

    // Getters
    int getDay() const;
    int getMonth() const;
    int getYear() const;

    //this returns true if the date is earlier than all the other dates
    bool isBefore(const Date& other) const;

    // Returns the date formatted as "DD/MM/YYYY"
    std::string toString() const;

private:
    int day;
    int month;
    int year;

    // Helper:number of days in a given month (accounts for leap years)
    int daysInMonth(int month, int year) const;
};

#endif // DATE_H10_PROJECT_EE2010_DATE_H