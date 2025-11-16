#ifndef DATETIME_H
#define DATETIME_H

#include <string>
#include <iostream>

/**
 * DateTime class demonstrating proper member initialization
 * 
 * Item 4 demonstrations:
 * - Member initialization list usage
 * - Const member initialization
 * - Default parameter initialization
 * - Copy constructor initialization
 */
class DateTime {
private:
    const int year_;     // Const member - must be initialized in initialization list
    int month_;
    int day_;
    int hour_;
    int minute_;
    
    // Static member for validation - demonstrates static initialization
    static const int MONTHS_IN_YEAR;
    static const int MAX_DAYS_IN_MONTH[];
    static int instance_count_;  // Will be initialized in .cpp file

public:
    // Constructor with member initialization list (GOOD practice)
    DateTime(int year = 2025, int month = 1, int day = 1, 
             int hour = 0, int minute = 0);
    
    // Copy constructor - proper initialization
    DateTime(const DateTime& other);
    
    // Assignment operator
    DateTime& operator=(const DateTime& other);
    
    // Destructor
    ~DateTime();
    
    // Getters
    int getYear() const { return year_; }
    int getMonth() const { return month_; }
    int getDay() const { return day_; }
    int getHour() const { return hour_; }
    int getMinute() const { return minute_; }
    
    // Utility methods
    std::string toString() const;
    bool isValid() const;
    bool isBefore(const DateTime& other) const;
    bool isAfter(const DateTime& other) const;
    
    // Static method to get instance count
    static int getInstanceCount() { return instance_count_; }
    
    // Operators
    bool operator==(const DateTime& other) const;
    bool operator<(const DateTime& other) const;
    friend std::ostream& operator<<(std::ostream& os, const DateTime& dt);
};

#endif // DATETIME_H