#ifndef CUSTOMER_H
#define CUSTOMER_H

#include <string>
#include <vector>
#include <memory>

// Forward declaration
class Reservation;

/**
 * Customer class demonstrating proper initialization practices and compiler-generated functions
 * 
 * ITEM 4 demonstrations:
 * - String member initialization
 * - Vector member initialization  
 * - Smart pointer initialization
 * - Member initialization list usage
 * 
 * ITEM 5 demonstrations:
 * The Customer class has custom copy operations, so compiler generates:
 * ✅ Default constructor - NO (we have custom constructor)
 * ✅ Copy constructor - CUSTOM (we define it explicitly) 
 * ✅ Copy assignment - CUSTOM (we define it explicitly)
 * ✅ Destructor - CUSTOM (we define it explicitly)
 * ✅ Move constructor - NO (compiler won't generate due to custom copy operations)
 * ✅ Move assignment - NO (compiler won't generate due to custom copy operations)
 * 
 * ITEM 6 demonstrations:
 * Customer CAN be copied (customers might have multiple accounts, backups needed)
 * We explicitly ALLOW copying but provide custom implementation for deep copy of reservations
 */
class Customer {
private:
    static int next_customer_id_;  // Static member for auto-incrementing IDs
    
    const int customer_id_;        // Const member - must be initialized
    std::string name_;
    std::string phone_;
    std::string email_;
    
    // Container of reservations - demonstrates container initialization
    std::vector<std::shared_ptr<Reservation>> reservations_;
    
    // Member to track loyalty points
    int loyalty_points_;
    
    // Boolean flag for VIP status
    bool is_vip_;

public:
    // Constructor with member initialization list
    Customer(const std::string& name, 
             const std::string& phone = "", 
             const std::string& email = "");
    
    // Copy constructor
    Customer(const Customer& other);
    
    // Assignment operator
    Customer& operator=(const Customer& other);
    
    // Destructor
    ~Customer();
    
    // Getters
    int getCustomerId() const { return customer_id_; }
    const std::string& getName() const { return name_; }
    const std::string& getPhone() const { return phone_; }
    const std::string& getEmail() const { return email_; }
    int getLoyaltyPoints() const { return loyalty_points_; }
    bool isVIP() const { return is_vip_; }
    
    // Setters with validation
    void setPhone(const std::string& phone);
    void setEmail(const std::string& email);
    void addLoyaltyPoints(int points);
    void setVIPStatus(bool status) { is_vip_ = status; }
    
    // Reservation management
    void addReservation(std::shared_ptr<Reservation> reservation);
    void removeReservation(int reservation_id);
    const std::vector<std::shared_ptr<Reservation>>& getReservations() const;
    
    // Utility methods
    std::string toString() const;
    bool hasValidContactInfo() const;
    
    // Static method
    static int getNextCustomerId() { return next_customer_id_; }
    
    // Operators
    bool operator==(const Customer& other) const;
    friend std::ostream& operator<<(std::ostream& os, const Customer& customer);
};

#endif // CUSTOMER_H