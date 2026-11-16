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




};





#endif //GROUP10_PROJECT_EE2010_DATE_H