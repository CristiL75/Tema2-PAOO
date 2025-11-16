#ifndef ITEM5_EXAMPLES_H
#define ITEM5_EXAMPLES_H

#include <string>
#include <vector>
#include <iostream>

/**
 * Item 5: Know what functions C++ silently writes and calls
 * Item 6: Explicitly disallow the use of compiler-generated functions you do not want
 * 
 * C++ automatically provides these functions if you don't declare them yourself:
 * 1. Default constructor (if no constructors are declared)
 * 2. Copy constructor
 * 3. Copy assignment operator
 * 4. Destructor
 * 5. Move constructor (C++11+)
 * 6. Move assignment operator (C++11+)
 * 
 * Item 6 shows how to prevent unwanted function generation
 */

/**
 * EXAMPLE 1: Class that gets ALL compiler-generated functions
 * 
 * When you write an "empty" class, the compiler generates everything for you.
 * This demonstrates what the compiler silently creates.
 */
class SimpleOrder {
    // NO user-declared functions - compiler generates everything!
public:
    int order_id;
    std::string customer_name;
    double total_amount;
    
    // Compiler silently generates:
    // SimpleOrder();                                    // Default constructor
    // SimpleOrder(const SimpleOrder& other);           // Copy constructor  
    // SimpleOrder& operator=(const SimpleOrder& rhs);  // Copy assignment operator
    // ~SimpleOrder();                                   // Destructor
    // SimpleOrder(SimpleOrder&& other);                // Move constructor (C++11)
    // SimpleOrder& operator=(SimpleOrder&& rhs);       // Move assignment (C++11)
};

/**
 * EXAMPLE 2: Demonstrating what compiler-generated functions actually do
 * 
 * This class shows explicitly what the compiler would generate,
 * with added logging to see when these functions are called.
 */
class TrackedReservation {
private:
    static int construction_count_;
    static int copy_count_;
    static int assignment_count_;
    static int destruction_count_;
    
public:
    int reservation_id;
    std::string customer_name;
    std::string table_info;
    
    // Explicitly defining what compiler would generate (with tracking)
    
    // Default constructor - compiler generates if no other constructors exist
    TrackedReservation() 
        : reservation_id(0), customer_name(""), table_info("") 
    {
        ++construction_count_;
        std::cout << "TrackedReservation default constructor called. Count: " 
                  << construction_count_ << std::endl;
    }
    
    // Copy constructor - compiler generates memberwise copy
    TrackedReservation(const TrackedReservation& other)
        : reservation_id(other.reservation_id),
          customer_name(other.customer_name),
          table_info(other.table_info)
    {
        ++copy_count_;
        std::cout << "TrackedReservation copy constructor called. Count: " 
                  << copy_count_ << std::endl;
    }
    
    // Copy assignment operator - compiler generates memberwise assignment
    TrackedReservation& operator=(const TrackedReservation& rhs) {
        if (this != &rhs) {  // Self-assignment check (compiler doesn't do this!)
            reservation_id = rhs.reservation_id;
            customer_name = rhs.customer_name;
            table_info = rhs.table_info;
        }
        ++assignment_count_;
        std::cout << "TrackedReservation copy assignment called. Count: " 
                  << assignment_count_ << std::endl;
        return *this;
    }
    
    // Destructor - compiler generates empty destructor for classes with no base/members needing destruction
    ~TrackedReservation() {
        ++destruction_count_;
        std::cout << "TrackedReservation destructor called. Count: " 
                  << destruction_count_ << std::endl;
    }
    
    // Static methods to check counts
    static void printStatistics() {
        std::cout << "\n=== TrackedReservation Statistics ===" << std::endl;
        std::cout << "Constructions: " << construction_count_ << std::endl;
        std::cout << "Copies: " << copy_count_ << std::endl;
        std::cout << "Assignments: " << assignment_count_ << std::endl;
        std::cout << "Destructions: " << destruction_count_ << std::endl;
    }
    
    static void resetStatistics() {
        construction_count_ = copy_count_ = assignment_count_ = destruction_count_ = 0;
    }
};

/**
 * EXAMPLE 3: When the compiler REFUSES to generate functions
 * 
 * The compiler won't generate copy constructor or copy assignment operator if:
 * - Class contains const members
 * - Class contains reference members  
 * - Class has a base class with inaccessible copy operations
 */
class ProblematicOrder {
private:
    const int order_id_;          // CONST member
    std::string& customer_ref_;   // REFERENCE member
    
public:
    // We MUST provide a constructor because of const and reference members
    ProblematicOrder(int id, std::string& customer) 
        : order_id_(id), customer_ref_(customer) {}
    
    // Compiler CANNOT generate copy constructor because:
    // - Can't assign to const member order_id_
    // - Can't rebind reference customer_ref_
    
    // Compiler CANNOT generate copy assignment operator because:
    // - Can't assign to const member
    // - Can't reassign reference
    
    // If you try to copy this class, you'll get compiler errors!
    // ProblematicOrder order1(1, name);
    // ProblematicOrder order2 = order1;  // COMPILER ERROR!
    // ProblematicOrder order3(2, name2);
    // order3 = order1;                   // COMPILER ERROR!
    
    int getOrderId() const { return order_id_; }
    const std::string& getCustomerName() const { return customer_ref_; }
};

/**
 * EXAMPLE 4: Explicitly controlling compiler-generated functions
 * 
 * C++11 allows explicit control with = default and = delete
 */
class ControlledMenuItem {
private:
    int item_id_;
    std::string name_;
    double price_;
    
public:
    // Explicitly request compiler-generated default constructor
    ControlledMenuItem() = default;
    
    // Custom constructor
    ControlledMenuItem(int id, const std::string& name, double price)
        : item_id_(id), name_(name), price_(price) {}
    
    // Explicitly request compiler-generated copy constructor
    ControlledMenuItem(const ControlledMenuItem&) = default;
    
    // Explicitly DELETE copy assignment operator - prevent copying via assignment
    ControlledMenuItem& operator=(const ControlledMenuItem&) = delete;
    
    // Explicitly request compiler-generated move constructor
    ControlledMenuItem(ControlledMenuItem&&) = default;
    
    // Explicitly request compiler-generated move assignment
    ControlledMenuItem& operator=(ControlledMenuItem&&) = default;
    
    // Explicitly request compiler-generated destructor
    ~ControlledMenuItem() = default;
    
    // This class can be:
    // - Default constructed: ControlledMenuItem item;
    // - Copy constructed: ControlledMenuItem item2(item);
    // - Move constructed: ControlledMenuItem item3(std::move(item));
    // - Move assigned: item = std::move(item2);
    
    // But CANNOT be copy assigned:
    // item3 = item;  // COMPILER ERROR - explicitly deleted!
    
    int getId() const { return item_id_; }
    const std::string& getName() const { return name_; }
    double getPrice() const { return price_; }
};

/**
 * EXAMPLE 5: Rule of Three/Five demonstration
 * 
 * If you need to define one of destructor, copy constructor, or copy assignment operator,
 * you probably need to define all three (Rule of Three).
 * C++11 extends this to Rule of Five (adding move constructor and move assignment).
 */
class ResourceOwningTable {
private:
    int* table_data_;      // Raw pointer - owns the resource
    std::string table_name_;
    size_t data_size_;
    
public:
    // Constructor
    ResourceOwningTable(const std::string& name, size_t size) 
        : table_data_(new int[size]), table_name_(name), data_size_(size)
    {
        // Initialize data
        for (size_t i = 0; i < data_size_; ++i) {
            table_data_[i] = static_cast<int>(i);
        }
        std::cout << "ResourceOwningTable '" << table_name_ << "' constructed with " 
                  << data_size_ << " elements" << std::endl;
    }
    
    // Rule of Five implementation:
    
    // 1. Destructor - MUST define because we own raw pointer
    ~ResourceOwningTable() {
        delete[] table_data_;
        std::cout << "ResourceOwningTable '" << table_name_ << "' destroyed" << std::endl;
    }
    
    // 2. Copy constructor - MUST define for deep copy
    ResourceOwningTable(const ResourceOwningTable& other) 
        : table_data_(new int[other.data_size_]), 
          table_name_(other.table_name_ + "_copy"), 
          data_size_(other.data_size_)
    {
        // Deep copy the data
        for (size_t i = 0; i < data_size_; ++i) {
            table_data_[i] = other.table_data_[i];
        }
        std::cout << "ResourceOwningTable '" << table_name_ << "' copy constructed" << std::endl;
    }
    
    // 3. Copy assignment operator - MUST define for proper assignment
    ResourceOwningTable& operator=(const ResourceOwningTable& rhs) {
        if (this != &rhs) {  // Self-assignment check
            // Clean up existing resource
            delete[] table_data_;
            
            // Copy new data
            data_size_ = rhs.data_size_;
            table_name_ = rhs.table_name_ + "_assigned";
            table_data_ = new int[data_size_];
            
            for (size_t i = 0; i < data_size_; ++i) {
                table_data_[i] = rhs.table_data_[i];
            }
            
            std::cout << "ResourceOwningTable '" << table_name_ << "' copy assigned" << std::endl;
        }
        return *this;
    }
    
    // 4. Move constructor - Efficient transfer of resources
    ResourceOwningTable(ResourceOwningTable&& other) noexcept
        : table_data_(other.table_data_), 
          table_name_(std::move(other.table_name_)), 
          data_size_(other.data_size_)
    {
        // Null out the moved-from object
        other.table_data_ = nullptr;
        other.data_size_ = 0;
        
        std::cout << "ResourceOwningTable '" << table_name_ << "' move constructed" << std::endl;
    }
    
    // 5. Move assignment operator - Efficient assignment
    ResourceOwningTable& operator=(ResourceOwningTable&& rhs) noexcept {
        if (this != &rhs) {  // Self-assignment check
            // Clean up existing resource
            delete[] table_data_;
            
            // Move resources
            table_data_ = rhs.table_data_;
            table_name_ = std::move(rhs.table_name_);
            data_size_ = rhs.data_size_;
            
            // Null out the moved-from object
            rhs.table_data_ = nullptr;
            rhs.data_size_ = 0;
            
            std::cout << "ResourceOwningTable '" << table_name_ << "' move assigned" << std::endl;
        }
        return *this;
    }
    
    // Utility methods
    const std::string& getName() const { return table_name_; }
    size_t getSize() const { return data_size_; }
    int getData(size_t index) const { 
        return (index < data_size_) ? table_data_[index] : -1; 
    }
};

/**
 * EXAMPLE 6: Base class affecting derived class generation
 * 
 * When base class doesn't have accessible copy operations,
 * derived class can't get compiler-generated copy operations
 */
class BaseEquipment {
protected:
    std::string equipment_name_;
    
public:
    BaseEquipment(const std::string& name) : equipment_name_(name) {}
    
    // Make copy constructor private - derived classes can't copy
private:
    BaseEquipment(const BaseEquipment&) = default;
    BaseEquipment& operator=(const BaseEquipment&) = default;
    
public:
    virtual ~BaseEquipment() = default;  // Virtual destructor for polymorphism
    const std::string& getName() const { return equipment_name_; }
};

class KitchenEquipment : public BaseEquipment {
private:
    int power_rating_;
    
public:
    KitchenEquipment(const std::string& name, int power) 
        : BaseEquipment(name), power_rating_(power) {}
    
    // Compiler CANNOT generate copy constructor or copy assignment
    // because base class has inaccessible copy operations
    
    // KitchenEquipment oven1("Oven", 2000);
    // KitchenEquipment oven2 = oven1;  // COMPILER ERROR!
    
    int getPowerRating() const { return power_rating_; }
};

//==============================================================================
// ITEM 6: Explicitly disallow compiler-generated functions you do not want
//==============================================================================

/**
 * ITEM 6 TECHNIQUE 1: Private declaration (Pre-C++11)
 * 
 * Declare copy constructor and assignment operator as private
 * but don't define them. This prevents:
 * 1. External code from copying (compile error)
 * 2. Member/friend functions from copying (link error)
 */
class NonCopyableRestaurant_Old {
private:
    std::string name_;
    int license_number_;
    
    // PRIVATE and UNIMPLEMENTED - prevents copying
    NonCopyableRestaurant_Old(const NonCopyableRestaurant_Old&);
    NonCopyableRestaurant_Old& operator=(const NonCopyableRestaurant_Old&);
    
public:
    NonCopyableRestaurant_Old(const std::string& name, int license) 
        : name_(name), license_number_(license) {}
    
    const std::string& getName() const { return name_; }
    int getLicenseNumber() const { return license_number_; }
    
    // This would cause COMPILE ERROR:
    // NonCopyableRestaurant_Old rest2 = rest1;
};

/**
 * ITEM 6 TECHNIQUE 2: = delete (C++11 and later) - PREFERRED
 * 
 * Explicitly delete unwanted functions. This is clearer and gives
 * better error messages than the private technique.
 */
class NonCopyableRestaurant {
private:
    std::string name_;
    int license_number_;
    
public:
    NonCopyableRestaurant(const std::string& name, int license) 
        : name_(name), license_number_(license) {}
    
    // EXPLICITLY DELETED - compiler will reject any copy attempts
    NonCopyableRestaurant(const NonCopyableRestaurant&) = delete;
    NonCopyableRestaurant& operator=(const NonCopyableRestaurant&) = delete;
    
    // We can still allow move operations if we want
    NonCopyableRestaurant(NonCopyableRestaurant&&) = default;
    NonCopyableRestaurant& operator=(NonCopyableRestaurant&&) = default;
    
    const std::string& getName() const { return name_; }
    int getLicenseNumber() const { return license_number_; }
    
    // This would cause COMPILE ERROR with clear message:
    // NonCopyableRestaurant rest2 = rest1; // Error: copy constructor deleted
};

/**
 * PRACTICAL EXAMPLE: Singleton Restaurant Manager
 * 
 * A restaurant management system where only one instance should exist.
 * We explicitly disallow copying to enforce singleton pattern.
 */
class RestaurantManager {
private:
    static RestaurantManager* instance_;
    std::vector<std::string> restaurants_;
    
    // Private constructor for singleton
    RestaurantManager() = default;
    
public:
    // Delete copy operations to prevent multiple instances
    RestaurantManager(const RestaurantManager&) = delete;
    RestaurantManager& operator=(const RestaurantManager&) = delete;
    
    // Delete move operations too (singleton shouldn't be movable)
    RestaurantManager(RestaurantManager&&) = delete;
    RestaurantManager& operator=(RestaurantManager&&) = delete;
    
    static RestaurantManager& getInstance() {
        if (!instance_) {
            instance_ = new RestaurantManager();
        }
        return *instance_;
    }
    
    void addRestaurant(const std::string& name) {
        restaurants_.push_back(name);
    }
    
    const std::vector<std::string>& getRestaurants() const {
        return restaurants_;
    }
    
    size_t getRestaurantCount() const {
        return restaurants_.size();
    }
    
    static void cleanup() {
        delete instance_;
        instance_ = nullptr;
    }
};

/**
 * MODERN EXAMPLE: RAII Resource with explicit control
 * 
 * A file handle class that should not be copied but can be moved.
 * This prevents accidentally duplicating file handles.
 */
class RestaurantOrderFile {
private:
    std::string filename_;
    bool is_open_;
    
public:
    explicit RestaurantOrderFile(const std::string& filename) 
        : filename_(filename), is_open_(true) {
        std::cout << "Opening order file: " << filename_ << std::endl;
    }
    
    ~RestaurantOrderFile() {
        if (is_open_) {
            std::cout << "Closing order file: " << filename_ << std::endl;
        }
    }
    
    // Disable copy operations - we don't want multiple handles to same file
    RestaurantOrderFile(const RestaurantOrderFile&) = delete;
    RestaurantOrderFile& operator=(const RestaurantOrderFile&) = delete;
    
    // Enable move operations - ownership can be transferred
    RestaurantOrderFile(RestaurantOrderFile&& other) noexcept 
        : filename_(std::move(other.filename_)), is_open_(other.is_open_) {
        other.is_open_ = false;  // Other object no longer owns the file
        std::cout << "Moved order file: " << filename_ << std::endl;
    }
    
    RestaurantOrderFile& operator=(RestaurantOrderFile&& other) noexcept {
        if (this != &other) {
            if (is_open_) {
                std::cout << "Closing order file: " << filename_ << std::endl;
            }
            filename_ = std::move(other.filename_);
            is_open_ = other.is_open_;
            other.is_open_ = false;
            std::cout << "Move-assigned order file: " << filename_ << std::endl;
        }
        return *this;
    }
    
    const std::string& getFilename() const { return filename_; }
    bool isOpen() const { return is_open_; }
    
    void close() {
        if (is_open_) {
            std::cout << "Manually closing order file: " << filename_ << std::endl;
            is_open_ = false;
        }
    }
};

/**
 * BASE CLASS TECHNIQUE: Inherit from non-copyable base
 * 
 * This technique uses inheritance to make classes non-copyable.
 * Any class that inherits from NonCopyable cannot be copied.
 */
class NonCopyable {
protected:
    NonCopyable() = default;
    ~NonCopyable() = default;
    
public:
    NonCopyable(const NonCopyable&) = delete;
    NonCopyable& operator=(const NonCopyable&) = delete;
};

class UniqueTable : private NonCopyable {
private:
    int table_number_;
    std::string location_;
    
public:
    UniqueTable(int number, const std::string& location)
        : table_number_(number), location_(location) {}
    
    // Automatically non-copyable due to inheritance from NonCopyable
    // No need to explicitly delete copy operations
    
    int getTableNumber() const { return table_number_; }
    const std::string& getLocation() const { return location_; }
};

// Function declarations for demonstrations
void demonstrateCompilerGeneratedFunctions();
void demonstrateCompilerLimitations();
void demonstrateExplicitControl();
void demonstrateRuleOfFive();
void demonstrateItem6Techniques();
void demonstrateExplicitControl();
void demonstrateRuleOfFive();
void demonstrateBaseClassEffects();

#endif // ITEM5_EXAMPLES_H