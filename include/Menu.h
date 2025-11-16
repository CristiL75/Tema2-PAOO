#ifndef MENU_H
#define MENU_H

#include <string>
#include <vector>
#include <map>
#include <memory>

/**
 * MenuItem class demonstrating advanced initialization patterns
 * 
 * Item 4 demonstrations:
 * - Multiple constructor overloads with proper initialization
 * - Array member initialization
 * - Floating point initialization
 * - Boolean flag initialization
 */
class MenuItem {
public:
    enum class Category {
        APPETIZER,
        MAIN_COURSE,
        DESSERT,
        BEVERAGE,
        SPECIAL
    };

private:
    static int next_item_id_;           // Static ID generator
    
    const int item_id_;                 // Unique identifier
    const std::string name_;            // Item name
    const std::string description_;     // Item description
    const Category category_;           // Item category
    const double base_price_;           // Base price (const for price stability)
    
    // Nutritional info - demonstrates array-like member initialization
    std::vector<std::string> allergens_;     // List of allergens
    int calories_;                           // Calorie count
    bool is_vegetarian_;                     // Vegetarian flag
    bool is_vegan_;                         // Vegan flag
    bool is_gluten_free_;                   // Gluten-free flag
    bool is_available_;                     // Availability flag
    
    // Preparation info
    int prep_time_minutes_;             // Preparation time
    int popularity_score_;              // Popularity ranking

public:
    // Primary constructor - demonstrates comprehensive initialization
    MenuItem(const std::string& name,
             const std::string& description,
             Category category,
             double base_price,
             int calories = 0,
             int prep_time = 15,
             bool is_vegetarian = false,
             bool is_vegan = false,
             bool is_gluten_free = false);
    
    // Secondary constructor for simple items
    MenuItem(const std::string& name,
             Category category,
             double price);
    
    // Copy constructor
    MenuItem(const MenuItem& other);
    
    // Assignment operator
    MenuItem& operator=(const MenuItem& other);
    
    // Destructor
    ~MenuItem();
    
    // Getters
    int getItemId() const { return item_id_; }
    const std::string& getName() const { return name_; }
    const std::string& getDescription() const { return description_; }
    Category getCategory() const { return category_; }
    double getBasePrice() const { return base_price_; }
    int getCalories() const { return calories_; }
    bool isVegetarian() const { return is_vegetarian_; }
    bool isVegan() const { return is_vegan_; }
    bool isGlutenFree() const { return is_gluten_free_; }
    bool isAvailable() const { return is_available_; }
    int getPrepTime() const { return prep_time_minutes_; }
    int getPopularityScore() const { return popularity_score_; }
    
    // Allergen management
    void addAllergen(const std::string& allergen);
    void removeAllergen(const std::string& allergen);
    const std::vector<std::string>& getAllergens() const { return allergens_; }
    bool hasAllergen(const std::string& allergen) const;
    
    // Availability management
    void setAvailable(bool available) { is_available_ = available; }
    void updatePopularityScore(int score);
    
    // Utility methods
    std::string getCategoryString() const;
    double calculateDiscountedPrice(double discount_percent) const;
    std::string toString() const;
    
    // Static methods
    static int getNextItemId() { return next_item_id_; }
    
    // Operators
    bool operator==(const MenuItem& other) const;
    bool operator<(const MenuItem& other) const;  // For sorting by popularity
    friend std::ostream& operator<<(std::ostream& os, const MenuItem& item);
};

/**
 * Menu class demonstrating container and aggregate initialization
 * 
 * Item 4 demonstrations:
 * - Map container initialization
 * - Vector of objects initialization
 * - Aggregate object composition
 */
class Menu {
private:
    const std::string menu_name_;       // Menu identifier
    std::map<MenuItem::Category, std::vector<std::shared_ptr<MenuItem>>> items_by_category_;
    std::vector<std::shared_ptr<MenuItem>> all_items_;  // All items for easy access
    
    // Menu metadata
    bool is_seasonal_;                  // Seasonal menu flag
    std::string season_;               // Season name if seasonal
    double average_price_;             // Calculated average price
    int total_items_;                  // Item counter
    
    static int menu_count_;            // Static counter for menus

public:
    // Constructor with proper initialization
    Menu(const std::string& name, 
         bool is_seasonal = false,
         const std::string& season = "");
    
    // Copy constructor (deleted - menus should be unique)
    Menu(const Menu& other) = delete;
    
    // Assignment operator (deleted)
    Menu& operator=(const Menu& other) = delete;
    
    // Destructor
    ~Menu();
    
    // Item management
    void addMenuItem(std::shared_ptr<MenuItem> item);
    void removeMenuItem(int item_id);
    std::shared_ptr<MenuItem> findMenuItem(int item_id);
    std::shared_ptr<MenuItem> findMenuItemByName(const std::string& name);
    
    // Category access
    std::vector<std::shared_ptr<MenuItem>> getItemsByCategory(MenuItem::Category category) const;
    std::vector<std::shared_ptr<MenuItem>> getAvailableItems() const;
    std::vector<std::shared_ptr<MenuItem>> getVegetarianItems() const;
    std::vector<std::shared_ptr<MenuItem>> getItemsUnder(double max_price) const;
    
    // Getters
    const std::string& getName() const { return menu_name_; }
    bool isSeasonal() const { return is_seasonal_; }
    const std::string& getSeason() const { return season_; }
    double getAveragePrice() const { return average_price_; }
    int getTotalItems() const { return total_items_; }
    
    // Statistics
    void updateStatistics();
    double calculateTotalValue() const;
    MenuItem::Category getMostPopularCategory() const;
    
    // Display methods
    void displayByCategory() const;
    void displayAvailableItems() const;
    std::string toString() const;
    
    // Static methods
    static int getMenuCount() { return menu_count_; }
    
    friend std::ostream& operator<<(std::ostream& os, const Menu& menu);
};

#endif // MENU_H