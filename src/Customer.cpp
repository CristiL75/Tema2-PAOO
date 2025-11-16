#include "Customer.h"
#include "Reservation.h"
#include <algorithm>
#include <sstream>

// Static member initialization - CRITICAL for Item 4
int Customer::next_customer_id_ = 1000;  // Start customer IDs at 1000

// Constructor with member initialization list - demonstrates proper initialization
Customer::Customer(const std::string& name, 
                   const std::string& phone, 
                   const std::string& email)
    : customer_id_(next_customer_id_++),  // Const member - MUST initialize here
      name_(name),                        // String initialization
      phone_(phone),                      // String initialization  
      email_(email),                      // String initialization
      reservations_(),                    // Vector initialization (empty)
      loyalty_points_(0),                 // Initialize to zero
      is_vip_(false)                      // Initialize to false
{
    // Constructor body - validation and additional setup
    if (name_.empty()) {
        // In practice, you might throw an exception
        // For demo, we'll set a default name
        // Note: We can modify non-const members here
    }
    
    // Check if customer qualifies for initial VIP status
    if (hasValidContactInfo()) {
        loyalty_points_ = 10;  // Welcome bonus
    }
}

// Copy constructor - proper initialization of ALL members
Customer::Customer(const Customer& other)
    : customer_id_(next_customer_id_++),  // NEW unique ID (not copied)
      name_(other.name_),                  // Copy string
      phone_(other.phone_),                // Copy string
      email_(other.email_),                // Copy string
      reservations_(),                     // Empty reservations (don't copy reservations)
      loyalty_points_(other.loyalty_points_), // Copy points
      is_vip_(other.is_vip_)              // Copy VIP status
{
    // Note: Reservations are not copied to avoid complex ownership issues
    // In a real system, you might handle this differently
}

// Assignment operator
Customer& Customer::operator=(const Customer& other) {
    if (this != &other) {
        // Cannot assign to const member customer_id_
        // This demonstrates a limitation of const members
        name_ = other.name_;
        phone_ = other.phone_;
        email_ = other.email_;
        loyalty_points_ = other.loyalty_points_;
        is_vip_ = other.is_vip_;
        // Don't copy reservations - too complex for this demo
        reservations_.clear();
    }
    return *this;
}

// Destructor
Customer::~Customer() {
    // Vector and shared_ptr cleanup is automatic
    // This is just for demonstration
    reservations_.clear();
}

void Customer::setPhone(const std::string& phone) {
    phone_ = phone;
    // Update VIP status if needed
    if (!is_vip_ && hasValidContactInfo()) {
        addLoyaltyPoints(5);  // Bonus for adding contact info
    }
}

void Customer::setEmail(const std::string& email) {
    email_ = email;
    // Update VIP status if needed  
    if (!is_vip_ && hasValidContactInfo()) {
        addLoyaltyPoints(5);  // Bonus for adding contact info
    }
}

void Customer::addLoyaltyPoints(int points) {
    if (points > 0) {
        loyalty_points_ += points;
        
        // Automatic VIP upgrade
        if (loyalty_points_ >= 100 && !is_vip_) {
            is_vip_ = true;
        }
    }
}

void Customer::addReservation(std::shared_ptr<Reservation> reservation) {
    if (reservation) {
        reservations_.push_back(reservation);
        addLoyaltyPoints(10);  // Points for making a reservation
    }
}

void Customer::removeReservation(int reservation_id) {
    auto it = std::remove_if(reservations_.begin(), reservations_.end(),
        [reservation_id](const std::weak_ptr<Reservation>& weak_res) {
            if (auto res = weak_res.lock()) {
                return res->getReservationId() == reservation_id;
            }
            return true;  // Remove expired weak_ptrs
        });
    reservations_.erase(it, reservations_.end());
}

const std::vector<std::shared_ptr<Reservation>>& Customer::getReservations() const {
    return reservations_;
}

std::string Customer::toString() const {
    std::ostringstream oss;
    oss << "Customer #" << customer_id_ 
        << " - " << name_
        << " (Phone: " << (phone_.empty() ? "N/A" : phone_)
        << ", Email: " << (email_.empty() ? "N/A" : email_)
        << ", Points: " << loyalty_points_
        << ", VIP: " << (is_vip_ ? "Yes" : "No") << ")";
    return oss.str();
}

bool Customer::hasValidContactInfo() const {
    return !phone_.empty() || !email_.empty();
}

bool Customer::operator==(const Customer& other) const {
    return customer_id_ == other.customer_id_;
}

std::ostream& operator<<(std::ostream& os, const Customer& customer) {
    os << customer.toString();
    return os;
}