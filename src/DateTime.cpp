#include "DateTime.h"
#include <sstream>
#include <iomanip>

// Static member initialization - CRITICAL for Item 4
const int DateTime::MONTHS_IN_YEAR = 12;
const int DateTime::MAX_DAYS_IN_MONTH[] = {31, 29, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
int DateTime::instance_count_ = 0;  // Initialize static counter

// Constructor with member initialization list - GOOD practice
DateTime::DateTime(int year, int month, int day, int hour, int minute)
    : year_(year),          // Const member MUST be initialized here
      month_(month),
      day_(day),
      hour_(hour),
      minute_(minute)
{
    // Validation after initialization
    if (!isValid()) {
        // In a real application, you might throw an exception here
        // For now, we'll set to a default valid date
        // Note: We can't reassign const members, so this is a design consideration
    }
    ++instance_count_;  // Increment static counter
}

// Copy constructor - proper initialization of const members
DateTime::DateTime(const DateTime& other)
    : year_(other.year_),    // Const member initialization
      month_(other.month_),
      day_(other.day_),
      hour_(other.hour_),
      minute_(other.minute_)
{
    ++instance_count_;
}

// Assignment operator - Note: can't assign to const members
DateTime& DateTime::operator=(const DateTime& other) {
    if (this != &other) {
        // Cannot assign to const member year_
        // This is a limitation when using const members
        // In practice, you might not use const if you need assignment
        month_ = other.month_;
        day_ = other.day_;
        hour_ = other.hour_;
        minute_ = other.minute_;
    }
    return *this;
}

// Destructor
DateTime::~DateTime() {
    --instance_count_;  // Decrement static counter
}

std::string DateTime::toString() const {
    std::ostringstream oss;
    oss << std::setfill('0') 
        << std::setw(4) << year_ << "-"
        << std::setw(2) << month_ << "-" 
        << std::setw(2) << day_ << " "
        << std::setw(2) << hour_ << ":"
        << std::setw(2) << minute_;
    return oss.str();
}

bool DateTime::isValid() const {
    // Basic validation
    if (month_ < 1 || month_ > MONTHS_IN_YEAR) return false;
    if (day_ < 1 || day_ > MAX_DAYS_IN_MONTH[month_ - 1]) return false;
    if (hour_ < 0 || hour_ > 23) return false;
    if (minute_ < 0 || minute_ > 59) return false;
    if (year_ < 1900 || year_ > 2100) return false;
    
    // February leap year check (simplified)
    if (month_ == 2 && day_ == 29) {
        bool isLeap = (year_ % 4 == 0 && year_ % 100 != 0) || (year_ % 400 == 0);
        if (!isLeap) return false;
    }
    
    return true;
}

bool DateTime::isBefore(const DateTime& other) const {
    if (year_ != other.year_) return year_ < other.year_;
    if (month_ != other.month_) return month_ < other.month_;
    if (day_ != other.day_) return day_ < other.day_;
    if (hour_ != other.hour_) return hour_ < other.hour_;
    return minute_ < other.minute_;
}

bool DateTime::isAfter(const DateTime& other) const {
    return other.isBefore(*this);
}

bool DateTime::operator==(const DateTime& other) const {
    return year_ == other.year_ && 
           month_ == other.month_ && 
           day_ == other.day_ &&
           hour_ == other.hour_ && 
           minute_ == other.minute_;
}

bool DateTime::operator<(const DateTime& other) const {
    return isBefore(other);
}

std::ostream& operator<<(std::ostream& os, const DateTime& dt) {
    os << dt.toString();
    return os;
}