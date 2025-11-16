#ifndef RESERVATION_H
#define RESERVATION_H

#include "DateTime.h"
#include <string>
#include <memory>

// Forward declarations
class Customer;
class Table;

/**
 * Reservation class demonstrating comprehensive initialization practices
 * 
 * ITEM 4 demonstrations:
 * - Complex object initialization with dependencies
 * - Smart pointer initialization
 * - Member object initialization
 * - Initialization order importance
 * 
 * ITEM 5 demonstrations:
 * The Reservation class gets compiler-generated functions:
 * ❌ Default constructor - NO (we have custom constructor)
 * ✅ Copy constructor - COMPILER GENERATED (shallow copy of shared_ptrs is safe)
 * ✅ Copy assignment - COMPILER GENERATED (shallow copy of shared_ptrs is safe)
 * ✅ Destructor - COMPILER GENERATED (smart pointers clean themselves)
 * ❌ Move constructor - NO (not generated due to const members)
 * ❌ Move assignment - NO (not generated due to const members)
 * 
 * ITEM 6 demonstrations:
 * Reservation CAN be copied (reservations might need backups, history tracking)
 * - We rely on compiler-generated copy operations
 * - Shallow copy is safe because we use shared_ptr for customer and table
 * - Multiple reservations can reference the same customer/table safely
 * - Const members prevent accidental modification of key reservation data
 */
class Reservation {
public:
    enum class Status {
        PENDING,
        CONFIRMED,
        SEATED,
        COMPLETED,
        CANCELLED,
        NO_SHOW
    };

private:
    static int next_reservation_id_;  // Static ID generator
    
    const int reservation_id_;        // Const member - ID never changes
    std::shared_ptr<Customer> customer_;    // Smart pointer to customer
    std::shared_ptr<Table> table_;          // Smart pointer to table
    
    const DateTime reservation_time_; // Const member - reservation time
    const int party_size_;           // Const member - party size
    const int duration_minutes_;     // Const member - expected duration
    
    Status status_;                  // Current status
    DateTime created_at_;           // When reservation was created
    std::string special_requests_;   // Any special requests
    
    // Additional information
    bool confirmed_by_customer_;
    bool reminder_sent_;
    
public:
    // Constructor with member initialization list
    Reservation(std::shared_ptr<Customer> customer,
                std::shared_ptr<Table> table,
                const DateTime& reservation_time,
                int party_size,
                int duration_minutes = 120,  // Default 2 hours
                const std::string& special_requests = "");
    
    // Copy constructor
    Reservation(const Reservation& other);
    
    // Assignment operator
    Reservation& operator=(const Reservation& other);
    
    // Destructor
    ~Reservation();
    
    // Getters
    int getReservationId() const { return reservation_id_; }
    std::shared_ptr<Customer> getCustomer() const { return customer_; }
    std::shared_ptr<Table> getTable() const { return table_; }
    const DateTime& getReservationTime() const { return reservation_time_; }
    int getPartySize() const { return party_size_; }
    int getDurationMinutes() const { return duration_minutes_; }
    Status getStatus() const { return status_; }
    const DateTime& getCreatedAt() const { return created_at_; }
    const std::string& getSpecialRequests() const { return special_requests_; }
    bool isConfirmedByCustomer() const { return confirmed_by_customer_; }
    bool wasReminderSent() const { return reminder_sent_; }
    
    // Status management
    void setStatus(Status status);
    void confirmReservation();
    void cancelReservation();
    void markAsSeated();
    void markAsCompleted();
    void markAsNoShow();
    
    // Special requests management
    void addSpecialRequest(const std::string& request);
    void setReminderSent(bool sent) { reminder_sent_ = sent; }
    
    // Validation and utility methods
    bool isValid() const;
    bool isActive() const;  // Not cancelled or completed
    bool isUpcoming() const;
    DateTime getEndTime() const;
    std::string getStatusString() const;
    std::string toString() const;
    
    // Static methods
    static int getNextReservationId() { return next_reservation_id_; }
    
    // Operators
    bool operator==(const Reservation& other) const;
    bool operator<(const Reservation& other) const;  // For sorting by time
    friend std::ostream& operator<<(std::ostream& os, const Reservation& reservation);
};

#endif // RESERVATION_H