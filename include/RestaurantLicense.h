#ifndef RESTAURANT_LICENSE_H
#define RESTAURANT_LICENSE_H

#include <string>
#include <iostream>

/**
 * RestaurantLicense - Demonstrează Item 6 în context real
 * 
 * O licență de restaurant nu poate fi copiată - este unică pentru fiecare restaurant.
 * Demonstrează diferite tehnici Item 6:
 * 1. = delete (modern C++)
 * 2. Controlul explicit al funcțiilor generate
 * 3. Move semantics unde are sens
 */
class RestaurantLicense {
private:
    std::string license_number_;
    std::string restaurant_name_;
    std::string issue_date_;
    bool is_valid_;
    
    static int total_licenses_issued_;
    
public:
    // Constructor normal
    RestaurantLicense(const std::string& restaurant_name,
                     const std::string& issue_date = "2025-11-15");
    
    // ITEM 6: Explicit disallow of copy operations
    // Licențele nu pot fi copiate - fiecare restaurant are licență unică
    RestaurantLicense(const RestaurantLicense&) = delete;
    RestaurantLicense& operator=(const RestaurantLicense&) = delete;
    
    // Move operations sunt permise - transferul de proprietate este ok
    RestaurantLicense(RestaurantLicense&& other) noexcept;
    RestaurantLicense& operator=(RestaurantLicense&& other) noexcept;
    
    // Destructor
    ~RestaurantLicense();
    
    // Getters
    const std::string& getLicenseNumber() const { return license_number_; }
    const std::string& getRestaurantName() const { return restaurant_name_; }
    const std::string& getIssueDate() const { return issue_date_; }
    bool isValid() const { return is_valid_; }
    
    // Operations
    void revoke();
    void renew(const std::string& new_date);
    
    // Static methods
    static int getTotalLicensesIssued() { return total_licenses_issued_; }
    
    // Display
    std::string toString() const;
    friend std::ostream& operator<<(std::ostream& os, const RestaurantLicense& license);
};

/**
 * RestaurantSecrets - Demonstrează tehnica pre-C++11 (private + undefined)
 * 
 * Pentru a arăta diferența dintre tehnici vechi și noi
 */
class RestaurantSecrets {
private:
    std::string secret_recipe_;
    std::string supplier_contacts_;
    
    // ITEM 6 Pre-C++11: Declare private but don't define
    // Aceasta previne copierea prin compile/link errors
    RestaurantSecrets(const RestaurantSecrets&);
    RestaurantSecrets& operator=(const RestaurantSecrets&);
    
public:
    explicit RestaurantSecrets(const std::string& recipe);
    ~RestaurantSecrets();
    
    const std::string& getRecipe() const { return secret_recipe_; }
    void addSupplierContact(const std::string& contact);
    
    // Încercarea de a copia ar rezulta în:
    // RestaurantSecrets secrets2 = secrets1; // COMPILE ERROR (private)
    // Dacă ar fi friend sau member function: LINK ERROR (undefined)
};

/**
 * SingletonRestaurantConfig - Demonstrează singleton cu Item 6
 * 
 * Configurația restaurantului ar trebui să fie unică în aplicație
 */
class SingletonRestaurantConfig {
private:
    static SingletonRestaurantConfig* instance_;
    
    std::string currency_;
    double tax_rate_;
    int max_reservation_days_;
    
    // Private constructor pentru singleton pattern
    SingletonRestaurantConfig();
    
public:
    // ITEM 6: Delete all copy/move operations pentru singleton
    SingletonRestaurantConfig(const SingletonRestaurantConfig&) = delete;
    SingletonRestaurantConfig& operator=(const SingletonRestaurantConfig&) = delete;
    SingletonRestaurantConfig(SingletonRestaurantConfig&&) = delete;
    SingletonRestaurantConfig& operator=(SingletonRestaurantConfig&&) = delete;
    
    // Singleton access
    static SingletonRestaurantConfig& getInstance();
    static void cleanup();
    
    // Getters/Setters
    const std::string& getCurrency() const { return currency_; }
    void setCurrency(const std::string& currency) { currency_ = currency; }
    
    double getTaxRate() const { return tax_rate_; }
    void setTaxRate(double rate) { tax_rate_ = rate; }
    
    int getMaxReservationDays() const { return max_reservation_days_; }
    void setMaxReservationDays(int days) { max_reservation_days_ = days; }
    
    std::string toString() const;
};

/**
 * NonCopyableBase - Bază pentru clase care nu trebuie copiate
 * 
 * Demonstrează tehnica de moștenire pentru a face clasele non-copyable
 */
class NonCopyableBase {
protected:
    NonCopyableBase() = default;
    ~NonCopyableBase() = default;
    
    // ITEM 6: Base class technique - delete copy operations
    NonCopyableBase(const NonCopyableBase&) = delete;
    NonCopyableBase& operator=(const NonCopyableBase&) = delete;
};

/**
 * UniqueKitchenEquipment - Moștenește de la NonCopyableBase
 * 
 * Echipamentul de bucătărie este unic și nu poate fi copiat
 */
class UniqueKitchenEquipment : private NonCopyableBase {
private:
    std::string equipment_name_;
    int serial_number_;
    double purchase_price_;
    
    static int next_serial_number_;
    
public:
    UniqueKitchenEquipment(const std::string& name, double price);
    ~UniqueKitchenEquipment() = default;
    
    // Automatic non-copyable prin moștenire
    // Nu trebuie să declarăm explicit copy operations
    
    // Move operations sunt încă permise dacă le definim
    UniqueKitchenEquipment(UniqueKitchenEquipment&& other) noexcept;
    UniqueKitchenEquipment& operator=(UniqueKitchenEquipment&& other) noexcept;
    
    const std::string& getName() const { return equipment_name_; }
    int getSerialNumber() const { return serial_number_; }
    double getPurchasePrice() const { return purchase_price_; }
    
    static int getNextSerialNumber() { return next_serial_number_; }
    
    std::string toString() const;
};

// Funcții de demonstrare pentru Item 6
void demonstrateItem6NonCopyableClasses();
void demonstrateItem6Techniques();
void demonstrateItem6SingletonPattern();

#endif // RESTAURANT_LICENSE_H