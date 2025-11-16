/**
 * Bad Initialization Examples - Demonstrating what NOT to do
 * 
 * This file contains examples of poor initialization practices
 * that violate Item 4 principles from Effective C++
 */

#ifndef BAD_EXAMPLES_H
#define BAD_EXAMPLES_H

#include <string>
#include <vector>

/**
 * BAD EXAMPLE 1: Uninitialized primitive members
 * Problem: Primitive types are not automatically initialized
 */
class BadCustomer {
private:
    int customer_id;        // BAD: Not initialized!
    std::string name;       // OK: strings initialize themselves
    int loyalty_points;     // BAD: Not initialized!
    bool is_vip;           // BAD: Not initialized!
    
public:
    // BAD Constructor: Doesn't initialize all members
    BadCustomer(const std::string& customer_name) {
        name = customer_name;   // Assignment, not initialization
        // customer_id, loyalty_points, is_vip are uninitialized!
    }
    
    // BAD: Using uninitialized members
    int getCustomerId() const { return customer_id; }  // Undefined behavior!
    int getLoyaltyPoints() const { return loyalty_points; }  // Undefined behavior!
    bool isVIP() const { return is_vip; }  // Undefined behavior!
};

/**
 * BAD EXAMPLE 2: Wrong initialization order
 * Problem: Members are initialized in declaration order, not initialization list order
 */
class BadTable {
private:
    std::string table_info;  // Initialized FIRST (declaration order)
    int table_number;        // Initialized SECOND
    int capacity;           // Initialized THIRD
    
public:
    // BAD: Misleading initialization order
    BadTable(int num, int cap) 
        : capacity(cap),                                    // Actually 3rd
          table_number(num),                               // Actually 2nd  
          table_info("Table " + std::to_string(table_number)) // Actually 1st - PROBLEM!
    {
        // table_info uses table_number before it's initialized!
        // This causes undefined behavior
    }
};

/**
 * BAD EXAMPLE 3: Assignment instead of initialization
 * Problem: Performance penalty and doesn't work with const members
 */
class BadReservation {
private:
    std::string customer_name;
    std::vector<std::string> special_requests;
    
public:
    // BAD Constructor: Uses assignment instead of initialization
    BadReservation(const std::string& name, const std::vector<std::string>& requests) {
        customer_name = name;           // BAD: Assignment after default construction
        special_requests = requests;    // BAD: Assignment after default construction
        
        // This creates temporary objects, then assigns them
        // Much less efficient than direct initialization
    }
};

/**
 * BAD EXAMPLE 4: Static member initialization forgotten
 * Problem: Static members must be defined outside the class
 */
class BadRestaurant {
private:
    static int restaurant_count;  // BAD: Declared but not defined!
    std::string name;
    
public:
    BadRestaurant(const std::string& restaurant_name) : name(restaurant_name) {
        ++restaurant_count;  // BAD: Will cause linker error!
    }
    
    static int getCount() { return restaurant_count; }  // BAD: Will cause linker error!
};

/**
 * BAD EXAMPLE 5: Const member without initialization
 * Problem: Const members must be initialized in initialization list
 * 
 * NOTE: This class is commented out because it won't compile.
 * Uncomment to see the compiler error:
 * "error: uninitialized const member"
 */
/*
class BadDateTime {
private:
    const int year;    // BAD: Const member not initialized!
    int month;
    int day;
    
public:
    // BAD Constructor: Doesn't initialize const member
    BadDateTime(int m, int d) {
        // year = 2025;  // ERROR: Can't assign to const member
        month = m;
        day = d;
    }  // Compiler error: const member 'year' not initialized
};
*/

/**
 * BAD EXAMPLE 5 (Alternative): Shows why const members need initialization
 */
class BadDateTimeDemo {
private:
    int year;    // Non-const for demonstration
    int month;
    int day;
    
public:
    // This compiles but shows bad practice
    BadDateTimeDemo(int m, int d) {
        // year is uninitialized here - undefined behavior if accessed!
        month = m;
        day = d;
        // year remains uninitialized - problem!
    }
    
    int getYear() const { return year; }  // Undefined behavior!
};

/**
 * DEMONSTRATION: Function showing undefined behavior
 */
void demonstrateBadInitialization() {
    // This function would show undefined behavior due to bad initialization
    // DO NOT USE in production code!
    
    BadCustomer bad_customer("John Doe");
    
    // These calls have undefined behavior:
    // int id = bad_customer.getCustomerId();      // Could be any value!
    // int points = bad_customer.getLoyaltyPoints(); // Could be any value!
    // bool vip = bad_customer.isVIP();             // Could be true or false randomly!
    
    // The values could change between calls, or be different on different systems!
}

#endif // BAD_EXAMPLES_H