#include "Table.h"
#include "Reservation.h"
#include <sstream>

// Static member initialization
int Table::total_tables_ = 0;

// Constructor with member initialization list - demonstrates const member initialization
Table::Table(int table_number, 
             int capacity, 
             Type type,
             bool has_high_chairs,
             bool is_accessible)
    : table_number_(table_number),    // Const member - MUST initialize here
      capacity_(capacity),            // Const member - MUST initialize here  
      type_(type),                   // Const member - MUST initialize here
      status_(Status::AVAILABLE),    // Initialize to available
      current_reservation_(nullptr), // Initialize smart pointer to null
      has_high_chairs_(has_high_chairs),  // Initialize boolean
      is_accessible_(is_accessible)      // Initialize boolean
{
    // Validation in constructor body
    if (capacity_ <= 0) {
        // In practice, might throw exception
        // Can't modify const member here
    }
    
    if (table_number_ <= 0) {
        // In practice, might throw exception  
        // Can't modify const member here
    }
    
    ++total_tables_;  // Increment static counter
}

// Destructor
Table::~Table() {
    --total_tables_;  // Decrement static counter
    
    // Clear current reservation
    if (current_reservation_) {
        current_reservation_.reset();
    }
}

std::shared_ptr<Reservation> Table::getCurrentReservation() const {
    return current_reservation_;
}

void Table::setStatus(Status status) {
    Status old_status = status_;
    status_ = status;
    
    // If changing from reserved to available, clear reservation
    if (old_status == Status::RESERVED && status == Status::AVAILABLE) {
        current_reservation_.reset();
    }
}

void Table::reserve(std::shared_ptr<Reservation> reservation) {
    if (status_ == Status::AVAILABLE && reservation) {
        current_reservation_ = reservation;
        status_ = Status::RESERVED;
    }
}

void Table::clearReservation() {
    current_reservation_.reset();
    if (status_ == Status::RESERVED || status_ == Status::OCCUPIED) {
        status_ = Status::AVAILABLE;
    }
}

bool Table::isAvailable() const {
    return status_ == Status::AVAILABLE;
}

std::string Table::getTypeString() const {
    switch (type_) {
        case Type::REGULAR: return "Regular";
        case Type::WINDOW: return "Window";
        case Type::PRIVATE: return "Private";
        case Type::OUTDOOR: return "Outdoor";
        default: return "Unknown";
    }
}

std::string Table::getStatusString() const {
    switch (status_) {
        case Status::AVAILABLE: return "Available";
        case Status::RESERVED: return "Reserved";
        case Status::OCCUPIED: return "Occupied";
        case Status::OUT_OF_ORDER: return "Out of Order";
        default: return "Unknown";
    }
}

std::string Table::toString() const {
    std::ostringstream oss;
    oss << "Table #" << table_number_ 
        << " (Capacity: " << capacity_
        << ", Type: " << getTypeString()
        << ", Status: " << getStatusString()
        << ", High Chairs: " << (has_high_chairs_ ? "Yes" : "No")
        << ", Accessible: " << (is_accessible_ ? "Yes" : "No") << ")";
    return oss.str();
}

bool Table::operator==(const Table& other) const {
    return table_number_ == other.table_number_;
}

bool Table::operator<(const Table& other) const {
    return table_number_ < other.table_number_;
}

std::ostream& operator<<(std::ostream& os, const Table& table) {
    os << table.toString();
    return os;
}