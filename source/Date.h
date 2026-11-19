//
// Created by anton on 14/11/2026.
//


#define GROUP10_PROJECT_EE2010_DATE_H
#ifndef DATE_H
#define DATE_H
#include <string>

//date basically represents the calender date used for the product expiry dates
class Date {
public:
    Date(int day, int month, int year);

    int GetDay() const;
    int GetMonth() const;
    int GetYear() const;

    //this returns true if the date is earlier than all the other dates
    bool isBefore(const Date& date) const;
    //basically just formats the code in ''DD/MM/YYY'
    std::string toString() const;


private:
    int day;
    int month;
    int year;

    //extra realism i added leap year checkers
    int daysInMonth(int month, int year) const;







};






#endif //GROUP10_PROJECT_EE2010_DATE_H