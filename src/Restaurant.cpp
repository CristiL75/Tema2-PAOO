#include "Restaurant.h"
#include <algorithm>
#include <iostream>
#include <sstream>

// Static member initialization
int Restaurant::restaurant_count_ = 0;

// Constructor demonstrating comprehensive initialization
Restaurant::Restaurant(const std::string& name,
                      const std::string& address,
                      const std::string& phone,
                      int opening_hour,
                      int closing_hour)
    : name_(name),                          // Const string initialization
      address_(address),                    // Const string initialization
      phone_(phone),                        // Const string initialization
      tables_(),                           // Vector initialization (empty)
      customers_(),                        // Map initialization (empty)
      reservations_(),                     // Vector initialization (empty)
      opening_hour_(opening_hour),         // Const int initialization
      closing_hour_(closing_hour),         // Const int initialization
      is_open_(false),                     // Boolean initialization
      accepts_reservations_(true),         // Boolean initialization
      total_reservations_made_(0),         // Counter initialization
      total_customers_served_(0)           // Counter initialization
{
    // Validation in constructor body
    if (name_.empty()) {
        // In practice, might throw exception
        // Can't modify const member here
    }
    
    if (opening_hour_ >= closing_hour_ || 
        opening_hour_ < 0 || opening_hour_ > 23 ||
        closing_hour_ < 1 || closing_hour_ > 24) {
        // Invalid hours - in practice might throw exception
        // Can't modify const members here
    }
    
    ++restaurant_count_;  // Increment static counter
    
    // Initialize with some default tables
    initializeTables();
}

// Destructor
Restaurant::~Restaurant() {
    --restaurant_count_;  // Decrement static counter
    
    // Containers clean up automatically
    // Smart pointers clean up automatically
    tables_.clear();
    customers_.clear();
    reservations_.clear();
}

void Restaurant::initializeTables() {
    // Add some default tables - demonstrates proper object creation
    // Using make_unique for proper initialization
    
    // Regular tables
    for (int i = 1; i <= 10; ++i) {
        tables_.push_back(std::make_unique<Table>(i, 4, Table::Type::REGULAR));
    }
    
    // Window tables
    for (int i = 11; i <= 15; ++i) {
        tables_.push_back(std::make_unique<Table>(i, 2, Table::Type::WINDOW));
    }
    
    // Private tables
    tables_.push_back(std::make_unique<Table>(16, 8, Table::Type::PRIVATE, true, true));
    tables_.push_back(std::make_unique<Table>(17, 6, Table::Type::PRIVATE));
    
    // Outdoor tables
    for (int i = 18; i <= 20; ++i) {
        tables_.push_back(std::make_unique<Table>(i, 4, Table::Type::OUTDOOR));
    }
}

void Restaurant::addTable(int table_number, int capacity, 
                         Table::Type type,
                         bool has_high_chairs,
                         bool is_accessible) {
    // Check if table number already exists
    auto it = std::find_if(tables_.begin(), tables_.end(),
        [table_number](const std::unique_ptr<Table>& table) {
            return table->getTableNumber() == table_number;
        });
    
    if (it == tables_.end()) {
        // Table number doesn't exist, add new table
        tables_.push_back(std::make_unique<Table>(table_number, capacity, type, 
                                                 has_high_chairs, is_accessible));
    }
}

void Restaurant::openForBusiness() {
    is_open_ = true;
    std::cout << name_ << " is now open for business!" << std::endl;
}

void Restaurant::closeForBusiness() {
    is_open_ = false;
    std::cout << name_ << " is now closed." << std::endl;
}

void Restaurant::toggleReservationAcceptance() {
    accepts_reservations_ = !accepts_reservations_;
}

std::shared_ptr<Customer> Restaurant::addCustomer(const std::string& name,
                                                  const std::string& phone,
                                                  const std::string& email) {
    // Create new customer using make_shared for proper initialization
    auto customer = std::make_shared<Customer>(name, phone, email);
    
    // Add to customers map
    customers_[customer->getCustomerId()] = customer;
    
    return customer;
}

std::shared_ptr<Customer> Restaurant::findCustomer(int customer_id) {
    auto it = customers_.find(customer_id);
    return (it != customers_.end()) ? it->second : nullptr;
}

std::shared_ptr<Customer> Restaurant::findCustomerByPhone(const std::string& phone) {
    auto it = std::find_if(customers_.begin(), customers_.end(),
        [&phone](const std::pair<int, std::shared_ptr<Customer>>& pair) {
            return pair.second->getPhone() == phone;
        });
    
    return (it != customers_.end()) ? it->second : nullptr;
}

std::vector<Table*> Restaurant::getAvailableTables(int party_size, const DateTime& time) const {
    // Note: In a real implementation, 'time' would be used to check for conflicts
    // with existing reservations. For this demo, we only check current availability.
    (void)time;  // Suppress unused parameter warning
    
    std::vector<Table*> available_tables;
    
    for (const auto& table : tables_) {
        if (table->isAvailable() && table->getCapacity() >= party_size) {
            available_tables.push_back(table.get());
        }
    }
    
    return available_tables;
}

Table* Restaurant::findTable(int table_number) {
    auto it = std::find_if(tables_.begin(), tables_.end(),
        [table_number](const std::unique_ptr<Table>& table) {
            return table->getTableNumber() == table_number;
        });
    
    return (it != tables_.end()) ? it->get() : nullptr;
}

std::vector<Table*> Restaurant::getAllTables() const {
    std::vector<Table*> all_tables;
    
    for (const auto& table : tables_) {
        all_tables.push_back(table.get());
    }
    
    return all_tables;
}

std::shared_ptr<Reservation> Restaurant::makeReservation(
    std::shared_ptr<Customer> customer,
    const DateTime& reservation_time,
    int party_size,
    int duration_minutes,
    const std::string& special_requests) {
    
    if (!accepts_reservations_ || !customer) {
        return nullptr;
    }
    
    if (!isValidReservationTime(reservation_time)) {
        return nullptr;
    }
    
    // Find available table
    auto available_tables = getAvailableTables(party_size, reservation_time);
    if (available_tables.empty()) {
        return nullptr;  // No tables available
    }
    
    // Use the first available table that fits
    Table* selected_table = available_tables[0];
    
    // Create reservation using make_shared for proper initialization
    auto reservation = std::make_shared<Reservation>(
        customer,
        std::shared_ptr<Table>(selected_table, [](Table*) {}), // Non-owning shared_ptr
        reservation_time,
        party_size,
        duration_minutes,
        special_requests
    );
    
    // Add to reservations
    reservations_.push_back(reservation);
    
    // Reserve the table
    selected_table->reserve(reservation);
    
    // Add reservation to customer
    customer->addReservation(reservation);
    
    ++total_reservations_made_;
    
    return reservation;
}

bool Restaurant::cancelReservation(int reservation_id) {
    auto it = std::find_if(reservations_.begin(), reservations_.end(),
        [reservation_id](const std::shared_ptr<Reservation>& reservation) {
            return reservation->getReservationId() == reservation_id;
        });
    
    if (it != reservations_.end()) {
        (*it)->cancelReservation();
        return true;
    }
    
    return false;
}

std::shared_ptr<Reservation> Restaurant::findReservation(int reservation_id) {
    auto it = std::find_if(reservations_.begin(), reservations_.end(),
        [reservation_id](const std::shared_ptr<Reservation>& reservation) {
            return reservation->getReservationId() == reservation_id;
        });
    
    return (it != reservations_.end()) ? *it : nullptr;
}

std::vector<std::shared_ptr<Reservation>> Restaurant::getReservationsForDate(const DateTime& date) {
    std::vector<std::shared_ptr<Reservation>> date_reservations;
    
    for (const auto& reservation : reservations_) {
        const DateTime& res_time = reservation->getReservationTime();
        if (res_time.getYear() == date.getYear() &&
            res_time.getMonth() == date.getMonth() &&
            res_time.getDay() == date.getDay()) {
            date_reservations.push_back(reservation);
        }
    }
    
    return date_reservations;
}

std::vector<std::shared_ptr<Reservation>> Restaurant::getActiveReservations() {
    std::vector<std::shared_ptr<Reservation>> active_reservations;
    
    for (const auto& reservation : reservations_) {
        if (reservation->isActive()) {
            active_reservations.push_back(reservation);
        }
    }
    
    return active_reservations;
}

bool Restaurant::assignTableToReservation(int reservation_id, int table_number) {
    auto reservation = findReservation(reservation_id);
    auto table = findTable(table_number);
    
    if (reservation && table && table->isAvailable()) {
        // Clear old table if any
        if (auto old_table = reservation->getTable()) {
            old_table->clearReservation();
        }
        
        // Assign new table
        table->reserve(reservation);
        return true;
    }
    
    return false;
}

void Restaurant::seatReservation(int reservation_id) {
    auto reservation = findReservation(reservation_id);
    if (reservation) {
        reservation->markAsSeated();
    }
}

void Restaurant::completeReservation(int reservation_id) {
    auto reservation = findReservation(reservation_id);
    if (reservation) {
        reservation->markAsCompleted();
        ++total_customers_served_;
    }
}

bool Restaurant::isValidReservationTime(const DateTime& time) const {
    if (!time.isValid()) return false;
    
    int hour = time.getHour();
    return hour >= opening_hour_ && hour < closing_hour_;
}

std::string Restaurant::getOccupancyReport(const DateTime& date) const {
    auto reservations = const_cast<Restaurant*>(this)->getReservationsForDate(date);
    
    std::ostringstream oss;
    oss << "Occupancy Report for " << date.toString() << ":\n";
    oss << "Total reservations: " << reservations.size() << "\n";
    oss << "Total tables: " << tables_.size() << "\n";
    
    return oss.str();
}

std::string Restaurant::toString() const {
    std::ostringstream oss;
    oss << name_ << "\n"
        << "Address: " << address_ << "\n"
        << "Phone: " << phone_ << "\n"
        << "Hours: " << opening_hour_ << ":00 - " << closing_hour_ << ":00\n"
        << "Status: " << (is_open_ ? "Open" : "Closed") << "\n"
        << "Accepts Reservations: " << (accepts_reservations_ ? "Yes" : "No") << "\n"
        << "Tables: " << tables_.size() << "\n"
        << "Customers: " << customers_.size() << "\n"
        << "Total Reservations Made: " << total_reservations_made_;
    
    return oss.str();
}

void Restaurant::displayAllTables() const {
    std::cout << "\n=== ALL TABLES ===" << std::endl;
    for (const auto& table : tables_) {
        std::cout << *table << std::endl;
    }
}

void Restaurant::displayAllCustomers() const {
    std::cout << "\n=== ALL CUSTOMERS ===" << std::endl;
    for (const auto& pair : customers_) {
        std::cout << *pair.second << std::endl;
    }
}

void Restaurant::displayReservationsForDate(const DateTime& date) const {
    auto reservations = const_cast<Restaurant*>(this)->getReservationsForDate(date);
    
    std::cout << "\n=== RESERVATIONS FOR " << date.toString() << " ===" << std::endl;
    for (const auto& reservation : reservations) {
        std::cout << *reservation << std::endl;
    }
}

std::ostream& operator<<(std::ostream& os, const Restaurant& restaurant) {
    os << restaurant.toString();
    return os;
}