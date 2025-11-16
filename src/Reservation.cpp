#include "Reservation.h"
#include "Customer.h"
#include "Table.h"
#include <sstream>

// Static member initialization
int Reservation::next_reservation_id_ = 1;

// Constructor demonstrating complex initialization with dependencies
Reservation::Reservation(std::shared_ptr<Customer> customer,
                        std::shared_ptr<Table> table,
                        const DateTime& reservation_time,
                        int party_size,
                        int duration_minutes,
                        const std::string& special_requests)
    : reservation_id_(next_reservation_id_++),     // Const member - unique ID
      customer_(customer),                         // Smart pointer initialization
      table_(table),                              // Smart pointer initialization  
      reservation_time_(reservation_time),        // Const member - copy constructor
      party_size_(party_size),                    // Const member
      duration_minutes_(duration_minutes),        // Const member
      status_(Status::PENDING),                   // Enum initialization
      created_at_(DateTime()),                    // Object initialization with default constructor
      special_requests_(special_requests),        // String initialization
      confirmed_by_customer_(false),              // Boolean initialization
      reminder_sent_(false)                       // Boolean initialization
{
    // Validation in constructor body
    if (!customer_ || !table_) {
        // In practice, might throw exception
        // For demo, we set status to indicate problem
        status_ = Status::CANCELLED;
        return;
    }
    
    if (party_size_ <= 0 || party_size_ > table_->getCapacity()) {
        status_ = Status::CANCELLED;
        return;
    }
    
    if (duration_minutes_ <= 0) {
        // Can't modify const member, so this is a design issue
        // In practice, you might use a different approach
    }
    
    // If validation passes, update created_at_ to current time
    // Note: This is a simplification - in practice you'd get actual current time
    created_at_ = DateTime(2025, 11, 15, 12, 0);  // Example current time
}

// Copy constructor - proper initialization of all members
Reservation::Reservation(const Reservation& other)
    : reservation_id_(next_reservation_id_++),     // NEW unique ID (don't copy)
      customer_(other.customer_),                   // Copy shared_ptr
      table_(other.table_),                        // Copy shared_ptr
      reservation_time_(other.reservation_time_),  // Copy const member
      party_size_(other.party_size_),              // Copy const member
      duration_minutes_(other.duration_minutes_),  // Copy const member
      status_(other.status_),                      // Copy enum
      created_at_(DateTime()),                     // New creation time
      special_requests_(other.special_requests_),  // Copy string
      confirmed_by_customer_(other.confirmed_by_customer_), // Copy boolean
      reminder_sent_(false)                        // Reset reminder flag
{
    // Set new creation time
    created_at_ = DateTime(2025, 11, 15, 12, 0);  // Current time
}

// Assignment operator
Reservation& Reservation::operator=(const Reservation& other) {
    if (this != &other) {
        // Cannot assign to const members (reservation_id_, reservation_time_, etc.)
        // This is a limitation of using const members
        customer_ = other.customer_;
        table_ = other.table_;
        status_ = other.status_;
        created_at_ = other.created_at_;
        special_requests_ = other.special_requests_;
        confirmed_by_customer_ = other.confirmed_by_customer_;
        reminder_sent_ = other.reminder_sent_;
    }
    return *this;
}

// Destructor
Reservation::~Reservation() {
    // Smart pointers clean up automatically
    // This is just for demonstration
}

void Reservation::setStatus(Status status) {
    Status old_status = status_;
    status_ = status;
    
    // Handle status transitions
    if (old_status != Status::CONFIRMED && status == Status::CONFIRMED) {
        confirmed_by_customer_ = true;
    }
}

void Reservation::confirmReservation() {
    if (status_ == Status::PENDING) {
        setStatus(Status::CONFIRMED);
    }
}

void Reservation::cancelReservation() {
    if (status_ != Status::COMPLETED && status_ != Status::CANCELLED) {
        setStatus(Status::CANCELLED);
        
        // Free up the table
        if (table_) {
            table_->clearReservation();
        }
    }
}

void Reservation::markAsSeated() {
    if (status_ == Status::CONFIRMED) {
        setStatus(Status::SEATED);
        
        // Update table status
        if (table_) {
            table_->setStatus(Table::Status::OCCUPIED);
        }
    }
}

void Reservation::markAsCompleted() {
    if (status_ == Status::SEATED) {
        setStatus(Status::COMPLETED);
        
        // Free up the table
        if (table_) {
            table_->clearReservation();
        }
        
        // Award loyalty points to customer
        if (customer_) {
            customer_->addLoyaltyPoints(20);  // Points for completed reservation
        }
    }
}

void Reservation::markAsNoShow() {
    if (status_ == Status::CONFIRMED) {
        setStatus(Status::NO_SHOW);
        
        // Free up the table
        if (table_) {
            table_->clearReservation();
        }
    }
}

void Reservation::addSpecialRequest(const std::string& request) {
    if (!request.empty()) {
        if (!special_requests_.empty()) {
            special_requests_ += "; ";
        }
        special_requests_ += request;
    }
}

bool Reservation::isValid() const {
    return customer_ && table_ && 
           party_size_ > 0 && 
           party_size_ <= table_->getCapacity() &&
           duration_minutes_ > 0 &&
           reservation_time_.isValid();
}

bool Reservation::isActive() const {
    return status_ != Status::CANCELLED && 
           status_ != Status::COMPLETED && 
           status_ != Status::NO_SHOW;
}

bool Reservation::isUpcoming() const {
    // Simplified - in practice you'd compare with current time
    DateTime now(2025, 11, 15, 12, 0);  // Example current time
    return isActive() && reservation_time_.isAfter(now);
}

DateTime Reservation::getEndTime() const {
    // Simplified calculation - in practice you'd properly add minutes
    DateTime end_time = reservation_time_;
    // This is a simplified version - proper time arithmetic would be more complex
    return end_time;
}

std::string Reservation::getStatusString() const {
    switch (status_) {
        case Status::PENDING: return "Pending";
        case Status::CONFIRMED: return "Confirmed";
        case Status::SEATED: return "Seated";
        case Status::COMPLETED: return "Completed";
        case Status::CANCELLED: return "Cancelled";
        case Status::NO_SHOW: return "No Show";
        default: return "Unknown";
    }
}

std::string Reservation::toString() const {
    std::ostringstream oss;
    oss << "Reservation #" << reservation_id_
        << " - " << (customer_ ? customer_->getName() : "No Customer")
        << " at Table #" << (table_ ? std::to_string(table_->getTableNumber()) : "No Table")
        << " on " << reservation_time_.toString()
        << " for " << party_size_ << " people"
        << " (" << getStatusString() << ")";
    
    if (!special_requests_.empty()) {
        oss << " - Special requests: " << special_requests_;
    }
    
    return oss.str();
}

bool Reservation::operator==(const Reservation& other) const {
    return reservation_id_ == other.reservation_id_;
}

bool Reservation::operator<(const Reservation& other) const {
    return reservation_time_ < other.reservation_time_;
}

std::ostream& operator<<(std::ostream& os, const Reservation& reservation) {
    os << reservation.toString();
    return os;
}