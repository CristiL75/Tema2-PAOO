#ifndef TABLE_H
#define TABLE_H

#include <string>
#include <memory>

// Forward declaration
class Reservation;

/**
 * Table class demonstrating initialization best practices and non-copyable design
 * 
 * ITEM 4 demonstrations:
 * - Const member initialization
 * - Enum initialization
 * - Smart pointer initialization
 * - Default member values
 * 
 * ITEM 5 demonstrations:
 * The Table class controls compiler-generated functions:
 * ❌ Default constructor - NO (we have custom constructor)
 * ❌ Copy constructor - EXPLICITLY DELETED (= delete)
 * ❌ Copy assignment - EXPLICITLY DELETED (= delete)
 * ✅ Destructor - CUSTOM (we define it explicitly)
 * ❌ Move constructor - NO (not generated when copy operations are deleted)
 * ❌ Move assignment - NO (not generated when copy operations are deleted)
 * 
 * ITEM 6 demonstrations:
 * Table CANNOT be copied (tables are unique physical objects)
 * - Copy constructor explicitly deleted with = delete
 * - Copy assignment operator explicitly deleted with = delete
 * - Each table represents a unique physical location in the restaurant
 * - Prevents accidental duplication of table objects
 */
class Table {
public:
    enum class Status {
        AVAILABLE,
        RESERVED,
        OCCUPIED,
        OUT_OF_ORDER
    };
    
    enum class Type {
        REGULAR,
        WINDOW,
        PRIVATE,
        OUTDOOR
    };

private:
    const int table_number_;      // Const member - table number never changes
    const int capacity_;          // Const member - capacity is fixed
    const Type type_;            // Const member - table type is fixed
    
    Status status_;              // Current status - can change
    std::shared_ptr<Reservation> current_reservation_;  // Current reservation
    
    // Additional properties
    bool has_high_chairs_;       // For families with children
    bool is_accessible_;         // Wheelchair accessible
    
    static int total_tables_;    // Static counter for total tables

public:
    // Constructor with member initialization list
    Table(int table_number, 
          int capacity, 
          Type type = Type::REGULAR,
          bool has_high_chairs = false,
          bool is_accessible = false);
    
    // ITEM 6: Explicitly disallow copying - tables are unique physical objects
    // Copy constructor (deleted - tables should be unique)
    Table(const Table& other) = delete;
    
    // Assignment operator (deleted - tables should not be reassigned)
    Table& operator=(const Table& other) = delete;
    
    // Destructor
    ~Table();
    
    // Getters
    int getTableNumber() const { return table_number_; }
    int getCapacity() const { return capacity_; }
    Type getType() const { return type_; }
    Status getStatus() const { return status_; }
    bool hasHighChairs() const { return has_high_chairs_; }
    bool isAccessible() const { return is_accessible_; }
    std::shared_ptr<Reservation> getCurrentReservation() const;
    
    // Status management
    void setStatus(Status status);
    void reserve(std::shared_ptr<Reservation> reservation);
    void clearReservation();
    bool isAvailable() const;
    
    // Utility methods
    std::string getTypeString() const;
    std::string getStatusString() const;
    std::string toString() const;
    
    // Static methods
    static int getTotalTables() { return total_tables_; }
    
    // Operators
    bool operator==(const Table& other) const;
    bool operator<(const Table& other) const;  // For sorting by table number
    friend std::ostream& operator<<(std::ostream& os, const Table& table);
};

#endif // TABLE_H