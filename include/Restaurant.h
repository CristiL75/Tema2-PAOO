#ifndef RESTAURANT_H
#define RESTAURANT_H

#include "Table.h"
#include "Customer.h"
#include "Reservation.h"
#include "DateTime.h"
#include <string>
#include <vector>
#include <map>
#include <memory>
#include <set>

/**
 * Restaurant class - Main management class demonstrating complex initialization
 * 
 * ITEM 4 demonstrations:
 * - Container initialization (vector, map, set)
 * - Complex object composition
 * - Static member initialization
 * - Proper initialization order for dependent objects
 * 
 * ITEM 5 demonstrations:
 * The Restaurant class controls compiler-generated functions:
 * ❌ Default constructor - NO (we have custom constructor)
 * ❌ Copy constructor - EXPLICITLY DELETED (= delete)
 * ❌ Copy assignment - EXPLICITLY DELETED (= delete)
 * ✅ Destructor - CUSTOM (we define it explicitly for cleanup)
 * ❌ Move constructor - NO (not generated when copy operations are deleted)
 * ❌ Move assignment - NO (not generated when copy operations are deleted)
 * 
 * ITEM 6 demonstrations:
 * Restaurant CANNOT be copied (restaurants are unique business entities)
 * - Copy constructor explicitly deleted with = delete
 * - Copy assignment operator explicitly deleted with = delete
 * - This prevents accidental duplication of restaurant objects
 * - Each restaurant object represents a unique physical location
 */
class Restaurant {
private:
    const std::string name_;          // Restaurant name - const
    const std::string address_;       // Address - const
    const std::string phone_;         // Phone - const
    
    // Collections - demonstrate container initialization
    std::vector<std::unique_ptr<Table>> tables_;           // All tables
    std::map<int, std::shared_ptr<Customer>> customers_;   // Customer database
    std::vector<std::shared_ptr<Reservation>> reservations_; // All reservations
    
    // Operating hours
    const int opening_hour_;          // Opening time
    const int closing_hour_;          // Closing time
    
    // Restaurant status
    bool is_open_;
    bool accepts_reservations_;
    
    // Statistics - demonstrate proper member initialization
    int total_reservations_made_;
    int total_customers_served_;
    
    // Static restaurant counter
    static int restaurant_count_;

public:
    // Constructor with comprehensive member initialization
    Restaurant(const std::string& name,
               const std::string& address,
               const std::string& phone,
               int opening_hour = 10,    // 10 AM
               int closing_hour = 22);   // 10 PM
    
    // ITEM 6: Explicitly disallow copying - restaurants should be unique
    // Copy constructor (deleted - restaurants should be unique)
    Restaurant(const Restaurant& other) = delete;
    
    // Assignment operator (deleted - restaurants should not be reassigned)
    Restaurant& operator=(const Restaurant& other) = delete;
    
    // Destructor
    ~Restaurant();
    
    // Initialization methods (called after construction)
    void initializeTables();
    void addTable(int table_number, int capacity, 
                  Table::Type type = Table::Type::REGULAR,
                  bool has_high_chairs = false,
                  bool is_accessible = false);
    
    // Getters
    const std::string& getName() const { return name_; }
    const std::string& getAddress() const { return address_; }
    const std::string& getPhone() const { return phone_; }
    int getOpeningHour() const { return opening_hour_; }
    int getClosingHour() const { return closing_hour_; }
    bool isOpen() const { return is_open_; }
    bool acceptsReservations() const { return accepts_reservations_; }
    
    // Restaurant operations
    void openForBusiness();
    void closeForBusiness();
    void toggleReservationAcceptance();
    
    // Customer management
    std::shared_ptr<Customer> addCustomer(const std::string& name,
                                          const std::string& phone = "",
                                          const std::string& email = "");
    std::shared_ptr<Customer> findCustomer(int customer_id);
    std::shared_ptr<Customer> findCustomerByPhone(const std::string& phone);
    
    // Table management
    std::vector<Table*> getAvailableTables(int party_size, const DateTime& time) const;
    Table* findTable(int table_number);
    std::vector<Table*> getAllTables() const;
    
    // Reservation management
    std::shared_ptr<Reservation> makeReservation(
        std::shared_ptr<Customer> customer,
        const DateTime& reservation_time,
        int party_size,
        int duration_minutes = 120,
        const std::string& special_requests = "");
    
    bool cancelReservation(int reservation_id);
    std::shared_ptr<Reservation> findReservation(int reservation_id);
    std::vector<std::shared_ptr<Reservation>> getReservationsForDate(const DateTime& date);
    std::vector<std::shared_ptr<Reservation>> getActiveReservations();
    
    // Table assignment
    bool assignTableToReservation(int reservation_id, int table_number);
    void seatReservation(int reservation_id);
    void completeReservation(int reservation_id);
    
    // Statistics and reporting
    int getTotalTables() const { return tables_.size(); }
    int getTotalCustomers() const { return customers_.size(); }
    int getTotalReservations() const { return total_reservations_made_; }
    int getTotalCustomersServed() const { return total_customers_served_; }
    
    // Utility methods
    bool isValidReservationTime(const DateTime& time) const;
    std::string getOccupancyReport(const DateTime& date) const;
    std::string toString() const;
    
    // Static methods
    static int getRestaurantCount() { return restaurant_count_; }
    
    // Display methods
    void displayAllTables() const;
    void displayAllCustomers() const;
    void displayReservationsForDate(const DateTime& date) const;
    
    friend std::ostream& operator<<(std::ostream& os, const Restaurant& restaurant);
};

#endif // RESTAURANT_H