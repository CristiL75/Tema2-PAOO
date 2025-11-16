#include "RestaurantLicense.h"
#include <sstream>
#include <iomanip>

// Static member definitions
int RestaurantLicense::total_licenses_issued_ = 0;
SingletonRestaurantConfig* SingletonRestaurantConfig::instance_ = nullptr;
int UniqueKitchenEquipment::next_serial_number_ = 1000;

// RestaurantLicense Implementation
RestaurantLicense::RestaurantLicense(const std::string& restaurant_name,
                                   const std::string& issue_date)
    : restaurant_name_(restaurant_name),
      issue_date_(issue_date),
      is_valid_(true) {
    
    // Generate unique license number
    ++total_licenses_issued_;
    std::ostringstream oss;
    oss << "LIC-2025-" << std::setfill('0') << std::setw(4) << total_licenses_issued_;
    license_number_ = oss.str();
    
    std::cout << "Restaurant License issued: " << license_number_ 
              << " for " << restaurant_name_ << std::endl;
}

RestaurantLicense::RestaurantLicense(RestaurantLicense&& other) noexcept
    : license_number_(std::move(other.license_number_)),
      restaurant_name_(std::move(other.restaurant_name_)),
      issue_date_(std::move(other.issue_date_)),
      is_valid_(other.is_valid_) {
    
    other.is_valid_ = false;  // Transfer ownership
    std::cout << "License transferred: " << license_number_ << std::endl;
}

RestaurantLicense& RestaurantLicense::operator=(RestaurantLicense&& other) noexcept {
    if (this != &other) {
        if (is_valid_) {
            std::cout << "Revoking old license: " << license_number_ << std::endl;
        }
        
        license_number_ = std::move(other.license_number_);
        restaurant_name_ = std::move(other.restaurant_name_);
        issue_date_ = std::move(other.issue_date_);
        is_valid_ = other.is_valid_;
        
        other.is_valid_ = false;
        std::cout << "License move-assigned: " << license_number_ << std::endl;
    }
    return *this;
}

RestaurantLicense::~RestaurantLicense() {
    if (is_valid_) {
        std::cout << "License expired: " << license_number_ << std::endl;
    }
}

void RestaurantLicense::revoke() {
    if (is_valid_) {
        is_valid_ = false;
        std::cout << "🚫 License revoked: " << license_number_ << std::endl;
    }
}

void RestaurantLicense::renew(const std::string& new_date) {
    issue_date_ = new_date;
    is_valid_ = true;
    std::cout << "License renewed: " << license_number_ << " on " << new_date << std::endl;
}

std::string RestaurantLicense::toString() const {
    std::ostringstream oss;
    oss << "License " << license_number_ << " for " << restaurant_name_
        << " (Issued: " << issue_date_ << ", Status: " 
        << (is_valid_ ? "Valid" : "Invalid") << ")";
    return oss.str();
}

std::ostream& operator<<(std::ostream& os, const RestaurantLicense& license) {
    os << license.toString();
    return os;
}

// RestaurantSecrets Implementation
RestaurantSecrets::RestaurantSecrets(const std::string& recipe)
    : secret_recipe_(recipe) {
    std::cout << "Secret recipe created (cannot be copied!)" << std::endl;
}

RestaurantSecrets::~RestaurantSecrets() {
    std::cout << "Secret recipe destroyed" << std::endl;
}

void RestaurantSecrets::addSupplierContact(const std::string& contact) {
    if (!supplier_contacts_.empty()) {
        supplier_contacts_ += "; ";
    }
    supplier_contacts_ += contact;
}

// SingletonRestaurantConfig Implementation
SingletonRestaurantConfig::SingletonRestaurantConfig()
    : currency_("USD"),
      tax_rate_(0.15),
      max_reservation_days_(30) {
    std::cout << "Restaurant configuration initialized" << std::endl;
}

SingletonRestaurantConfig& SingletonRestaurantConfig::getInstance() {
    if (!instance_) {
        instance_ = new SingletonRestaurantConfig();
    }
    return *instance_;
}

void SingletonRestaurantConfig::cleanup() {
    delete instance_;
    instance_ = nullptr;
    std::cout << "Restaurant configuration cleaned up" << std::endl;
}

std::string SingletonRestaurantConfig::toString() const {
    std::ostringstream oss;
    oss << "Config: Currency=" << currency_ 
        << ", Tax=" << (tax_rate_ * 100) << "%"
        << ", Max Reservation Days=" << max_reservation_days_;
    return oss.str();
}

// UniqueKitchenEquipment Implementation
UniqueKitchenEquipment::UniqueKitchenEquipment(const std::string& name, double price)
    : equipment_name_(name),
      serial_number_(next_serial_number_++),
      purchase_price_(price) {
    std::cout << "Kitchen equipment created: " << name 
              << " (Serial: " << serial_number_ << ")" << std::endl;
}

UniqueKitchenEquipment::UniqueKitchenEquipment(UniqueKitchenEquipment&& other) noexcept
    : equipment_name_(std::move(other.equipment_name_)),
      serial_number_(other.serial_number_),
      purchase_price_(other.purchase_price_) {
    
    other.serial_number_ = 0;  // Mark as moved
    std::cout << "Kitchen equipment moved: " << equipment_name_ 
              << " (Serial: " << serial_number_ << ")" << std::endl;
}

UniqueKitchenEquipment& UniqueKitchenEquipment::operator=(UniqueKitchenEquipment&& other) noexcept {
    if (this != &other) {
        equipment_name_ = std::move(other.equipment_name_);
        serial_number_ = other.serial_number_;
        purchase_price_ = other.purchase_price_;
        
        other.serial_number_ = 0;
        std::cout << "Kitchen equipment move-assigned: " << equipment_name_ 
                  << " (Serial: " << serial_number_ << ")" << std::endl;
    }
    return *this;
}

std::string UniqueKitchenEquipment::toString() const {
    std::ostringstream oss;
    oss << equipment_name_ << " (Serial: " << serial_number_ 
        << ", Price: $" << std::fixed << std::setprecision(2) << purchase_price_ << ")";
    return oss.str();
}

// Demonstration Functions
void demonstrateItem6NonCopyableClasses() {
    std::cout << "\n=========================================" << std::endl;
    std::cout << "ITEM 6: Non-Copyable Classes in Action" << std::endl;
    std::cout << "=========================================" << std::endl;
    
    std::cout << "\n1. Restaurant License (= delete technique):" << std::endl;
    RestaurantLicense license1("La Bella Vista", "2025-01-15");
    std::cout << "   " << license1 << std::endl;
    
    // Aceasta ar cauza COMPILE ERROR:
    // RestaurantLicense license2 = license1;  // ERROR: copy constructor deleted
    // RestaurantLicense license3;
    // license3 = license1;                    // ERROR: copy assignment deleted
    
    std::cout << "\n   But move operations work:" << std::endl;
    RestaurantLicense license4 = std::move(license1);  // Move constructor
    std::cout << "   After move: " << license4 << std::endl;
    
    std::cout << "\n2. Restaurant Secrets (private technique):" << std::endl;
    RestaurantSecrets secrets("Grandma's special sauce recipe");
    secrets.addSupplierContact("Premium Ingredients Ltd");
    std::cout << "   Recipe: " << secrets.getRecipe() << std::endl;
    
    // Aceasta ar cauza COMPILE ERROR:
    // RestaurantSecrets secrets2 = secrets;  // ERROR: copy constructor private
    
    std::cout << "\n3. Unique Kitchen Equipment (inheritance technique):" << std::endl;
    UniqueKitchenEquipment oven("Professional Oven", 5000.0);
    UniqueKitchenEquipment fryer("Deep Fryer", 2500.0);
    
    std::cout << "   " << oven.toString() << std::endl;
    std::cout << "   " << fryer.toString() << std::endl;
    
    // Aceasta ar cauza COMPILE ERROR:
    // UniqueKitchenEquipment oven2 = oven;  // ERROR: inherited non-copyable
    
    std::cout << "\n   But move operations work:" << std::endl;
    UniqueKitchenEquipment moved_oven = std::move(oven);
    std::cout << "   Moved: " << moved_oven.toString() << std::endl;
}

void demonstrateItem6Techniques() {
    std::cout << "\n=======================================" << std::endl;
    std::cout << "ITEM 6: Comparison of Techniques" << std::endl;
    std::cout << "=======================================" << std::endl;
    
    std::cout << "\nTechnique 1: = delete (C++11+, PREFERRED)" << std::endl;
    std::cout << "- Clear intent, better error messages" << std::endl;
    std::cout << "- Can be used with any function" << std::endl;
    std::cout << "- Detected at compile time" << std::endl;
    std::cout << "Example: RestaurantLicense uses = delete" << std::endl;
    
    std::cout << "\nTechnique 2: private + undefined (Pre-C++11)" << std::endl;
    std::cout << "- Less clear intent" << std::endl;
    std::cout << "- Link-time errors for member/friend access" << std::endl;
    std::cout << "- Only works for special member functions" << std::endl;
    std::cout << "Example: RestaurantSecrets uses private technique" << std::endl;
    
    std::cout << "\nTechnique 3: Inheritance from non-copyable base" << std::endl;
    std::cout << "- Automatic for all derived classes" << std::endl;
    std::cout << "- Consistent across class hierarchy" << std::endl;
    std::cout << "- Uses inheritance for non-is-a relationship" << std::endl;
    std::cout << "Example: UniqueKitchenEquipment inherits from NonCopyableBase" << std::endl;
}

void demonstrateItem6SingletonPattern() {
    std::cout << "\n====================================" << std::endl;
    std::cout << "ITEM 6: Singleton Pattern Example" << std::endl;
    std::cout << "====================================" << std::endl;
    
    std::cout << "\nSingleton ensures only one instance exists:" << std::endl;
    
    auto& config1 = SingletonRestaurantConfig::getInstance();
    auto& config2 = SingletonRestaurantConfig::getInstance();
    
    std::cout << "   Config1: " << config1.toString() << std::endl;
    std::cout << "   Config2: " << config2.toString() << std::endl;
    std::cout << "   Same instance? " << (&config1 == &config2 ? "YES" : "NO") << std::endl;
    
    // Modify configuration
    config1.setCurrency("EUR");
    config1.setTaxRate(0.20);
    config1.setMaxReservationDays(45);
    
    std::cout << "\n   After modification:" << std::endl;
    std::cout << "   Config1: " << config1.toString() << std::endl;
    std::cout << "   Config2: " << config2.toString() << std::endl;
    
    std::cout << "\n   ❌ These would cause COMPILE ERRORS:" << std::endl;
    std::cout << "   auto config3 = config1;           // Copy constructor deleted" << std::endl;
    std::cout << "   SingletonRestaurantConfig config4; // Constructor private" << std::endl;
    std::cout << "   config2 = config1;                // Assignment deleted" << std::endl;
    std::cout << "   auto config5 = std::move(config1); // Move constructor deleted" << std::endl;
    
    // Cleanup
    SingletonRestaurantConfig::cleanup();
}