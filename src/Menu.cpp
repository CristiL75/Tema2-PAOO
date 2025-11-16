#include "Menu.h"
#include <algorithm>
#include <numeric>
#include <iostream>
#include <sstream>
#include <iomanip>

// Static member initialization
int MenuItem::next_item_id_ = 1;
int Menu::menu_count_ = 0;

// MenuItem Implementation

// Primary constructor with comprehensive initialization
MenuItem::MenuItem(const std::string& name,
                  const std::string& description,
                  Category category,
                  double base_price,
                  int calories,
                  int prep_time,
                  bool is_vegetarian,
                  bool is_vegan,
                  bool is_gluten_free)
    : item_id_(next_item_id_++),        // Const member - unique ID
      name_(name),                      // String initialization
      description_(description),        // String initialization
      category_(category),              // Enum initialization
      base_price_(base_price),          // Const double initialization
      allergens_(),                     // Vector initialization (empty)
      calories_(calories),              // Int initialization
      is_vegetarian_(is_vegetarian),    // Boolean initialization
      is_vegan_(is_vegan),             // Boolean initialization
      is_gluten_free_(is_gluten_free), // Boolean initialization
      is_available_(true),             // Default to available
      prep_time_minutes_(prep_time),   // Int initialization
      popularity_score_(50)            // Default popularity score
{
    // Validation and adjustment in constructor body
    if (base_price_ < 0) {
        // In practice, might throw exception
        // Can't modify const member here
    }
    
    if (calories_ < 0) {
        calories_ = 0;  // Fix invalid calories
    }
    
    if (prep_time_minutes_ <= 0) {
        prep_time_minutes_ = 15;  // Default prep time
    }
    
    // Logical consistency checks
    if (is_vegan_ && !is_vegetarian_) {
        // Vegan items are automatically vegetarian
        is_vegetarian_ = true;
    }
}

// Secondary constructor for simple items
MenuItem::MenuItem(const std::string& name,
                  Category category,
                  double price)
    : item_id_(next_item_id_++),        // Const member initialization
      name_(name),                      // String initialization
      description_(""),                 // Empty description
      category_(category),              // Enum initialization
      base_price_(price),              // Const double initialization
      allergens_(),                     // Vector initialization (empty)
      calories_(0),                     // Default calories
      is_vegetarian_(false),           // Default not vegetarian
      is_vegan_(false),                // Default not vegan
      is_gluten_free_(false),          // Default contains gluten
      is_available_(true),             // Default available
      prep_time_minutes_(15),          // Default prep time
      popularity_score_(50)            // Default popularity
{
    // Simple constructor - minimal setup
}

// Copy constructor
MenuItem::MenuItem(const MenuItem& other)
    : item_id_(next_item_id_++),        // NEW unique ID (don't copy ID)
      name_(other.name_),               // Copy string
      description_(other.description_), // Copy string
      category_(other.category_),       // Copy enum
      base_price_(other.base_price_),   // Copy const double
      allergens_(other.allergens_),     // Copy vector
      calories_(other.calories_),       // Copy int
      is_vegetarian_(other.is_vegetarian_), // Copy boolean
      is_vegan_(other.is_vegan_),       // Copy boolean
      is_gluten_free_(other.is_gluten_free_), // Copy boolean
      is_available_(other.is_available_), // Copy boolean
      prep_time_minutes_(other.prep_time_minutes_), // Copy int
      popularity_score_(other.popularity_score_)    // Copy int
{
    // Copy constructor - all members properly initialized
}

// Assignment operator
MenuItem& MenuItem::operator=(const MenuItem& other) {
    if (this != &other) {
        // Cannot assign to const members (item_id_, name_, etc.)
        // This is a limitation of using const members
        // Copy non-const members only
        allergens_ = other.allergens_;
        calories_ = other.calories_;
        is_vegetarian_ = other.is_vegetarian_;
        is_vegan_ = other.is_vegan_;
        is_gluten_free_ = other.is_gluten_free_;
        is_available_ = other.is_available_;
        prep_time_minutes_ = other.prep_time_minutes_;
        popularity_score_ = other.popularity_score_;
    }
    return *this;
}

// Destructor
MenuItem::~MenuItem() {
    // Vector cleans up automatically
    allergens_.clear();
}

void MenuItem::addAllergen(const std::string& allergen) {
    if (!allergen.empty() && !hasAllergen(allergen)) {
        allergens_.push_back(allergen);
    }
}

void MenuItem::removeAllergen(const std::string& allergen) {
    auto it = std::find(allergens_.begin(), allergens_.end(), allergen);
    if (it != allergens_.end()) {
        allergens_.erase(it);
    }
}

bool MenuItem::hasAllergen(const std::string& allergen) const {
    return std::find(allergens_.begin(), allergens_.end(), allergen) != allergens_.end();
}

void MenuItem::updatePopularityScore(int score) {
    if (score >= 0 && score <= 100) {
        popularity_score_ = score;
    }
}

std::string MenuItem::getCategoryString() const {
    switch (category_) {
        case Category::APPETIZER: return "Appetizer";
        case Category::MAIN_COURSE: return "Main Course";
        case Category::DESSERT: return "Dessert";
        case Category::BEVERAGE: return "Beverage";
        case Category::SPECIAL: return "Special";
        default: return "Unknown";
    }
}

double MenuItem::calculateDiscountedPrice(double discount_percent) const {
    if (discount_percent < 0 || discount_percent > 100) {
        return base_price_;  // No discount for invalid values
    }
    return base_price_ * (1.0 - discount_percent / 100.0);
}

std::string MenuItem::toString() const {
    std::ostringstream oss;
    oss << std::fixed << std::setprecision(2);
    oss << name_ << " (#" << item_id_ << ") - $" << base_price_
        << " [" << getCategoryString() << "]";
    
    if (!description_.empty()) {
        oss << " - " << description_;
    }
    
    oss << " (" << calories_ << " cal, " << prep_time_minutes_ << " min)";
    
    // Add dietary info
    std::vector<std::string> dietary_info;
    if (is_vegetarian_) dietary_info.push_back("Vegetarian");
    if (is_vegan_) dietary_info.push_back("Vegan");
    if (is_gluten_free_) dietary_info.push_back("Gluten-Free");
    
    if (!dietary_info.empty()) {
        oss << " [";
        for (size_t i = 0; i < dietary_info.size(); ++i) {
            if (i > 0) oss << ", ";
            oss << dietary_info[i];
        }
        oss << "]";
    }
    
    if (!is_available_) {
        oss << " [UNAVAILABLE]";
    }
    
    return oss.str();
}

bool MenuItem::operator==(const MenuItem& other) const {
    return item_id_ == other.item_id_;
}

bool MenuItem::operator<(const MenuItem& other) const {
    return popularity_score_ > other.popularity_score_;  // Higher score = "less" for sorting
}

std::ostream& operator<<(std::ostream& os, const MenuItem& item) {
    os << item.toString();
    return os;
}

// Menu Implementation

// Constructor with comprehensive initialization
Menu::Menu(const std::string& name, 
           bool is_seasonal,
           const std::string& season)
    : menu_name_(name),                 // Const string initialization
      items_by_category_(),             // Map initialization (empty)
      all_items_(),                     // Vector initialization (empty)
      is_seasonal_(is_seasonal),        // Boolean initialization
      season_(season),                  // String initialization
      average_price_(0.0),              // Double initialization
      total_items_(0)                   // Int initialization
{
    // Initialize map with empty vectors for each category
    items_by_category_[MenuItem::Category::APPETIZER] = std::vector<std::shared_ptr<MenuItem>>();
    items_by_category_[MenuItem::Category::MAIN_COURSE] = std::vector<std::shared_ptr<MenuItem>>();
    items_by_category_[MenuItem::Category::DESSERT] = std::vector<std::shared_ptr<MenuItem>>();
    items_by_category_[MenuItem::Category::BEVERAGE] = std::vector<std::shared_ptr<MenuItem>>();
    items_by_category_[MenuItem::Category::SPECIAL] = std::vector<std::shared_ptr<MenuItem>>();
    
    ++menu_count_;  // Increment static counter
}

// Destructor
Menu::~Menu() {
    --menu_count_;  // Decrement static counter
    
    // Clear all containers
    items_by_category_.clear();
    all_items_.clear();
}

void Menu::addMenuItem(std::shared_ptr<MenuItem> item) {
    if (!item) return;  // Null check
    
    // Add to category-specific vector
    items_by_category_[item->getCategory()].push_back(item);
    
    // Add to all items vector
    all_items_.push_back(item);
    
    ++total_items_;
    updateStatistics();
}

void Menu::removeMenuItem(int item_id) {
    // Remove from all_items_
    auto all_it = std::remove_if(all_items_.begin(), all_items_.end(),
        [item_id](const std::shared_ptr<MenuItem>& item) {
            return item && item->getItemId() == item_id;
        });
    
    if (all_it != all_items_.end()) {
        all_items_.erase(all_it, all_items_.end());
        --total_items_;
        
        // Remove from category-specific vectors
        for (auto& pair : items_by_category_) {
            auto& category_items = pair.second;
            auto cat_it = std::remove_if(category_items.begin(), category_items.end(),
                [item_id](const std::shared_ptr<MenuItem>& item) {
                    return item && item->getItemId() == item_id;
                });
            category_items.erase(cat_it, category_items.end());
        }
        
        updateStatistics();
    }
}

std::shared_ptr<MenuItem> Menu::findMenuItem(int item_id) {
    auto it = std::find_if(all_items_.begin(), all_items_.end(),
        [item_id](const std::shared_ptr<MenuItem>& item) {
            return item && item->getItemId() == item_id;
        });
    
    return (it != all_items_.end()) ? *it : nullptr;
}

std::shared_ptr<MenuItem> Menu::findMenuItemByName(const std::string& name) {
    auto it = std::find_if(all_items_.begin(), all_items_.end(),
        [&name](const std::shared_ptr<MenuItem>& item) {
            return item && item->getName() == name;
        });
    
    return (it != all_items_.end()) ? *it : nullptr;
}

std::vector<std::shared_ptr<MenuItem>> Menu::getItemsByCategory(MenuItem::Category category) const {
    auto it = items_by_category_.find(category);
    return (it != items_by_category_.end()) ? it->second : std::vector<std::shared_ptr<MenuItem>>();
}

std::vector<std::shared_ptr<MenuItem>> Menu::getAvailableItems() const {
    std::vector<std::shared_ptr<MenuItem>> available_items;
    
    for (const auto& item : all_items_) {
        if (item && item->isAvailable()) {
            available_items.push_back(item);
        }
    }
    
    return available_items;
}

std::vector<std::shared_ptr<MenuItem>> Menu::getVegetarianItems() const {
    std::vector<std::shared_ptr<MenuItem>> vegetarian_items;
    
    for (const auto& item : all_items_) {
        if (item && item->isVegetarian()) {
            vegetarian_items.push_back(item);
        }
    }
    
    return vegetarian_items;
}

std::vector<std::shared_ptr<MenuItem>> Menu::getItemsUnder(double max_price) const {
    std::vector<std::shared_ptr<MenuItem>> affordable_items;
    
    for (const auto& item : all_items_) {
        if (item && item->getBasePrice() <= max_price) {
            affordable_items.push_back(item);
        }
    }
    
    return affordable_items;
}

void Menu::updateStatistics() {
    if (total_items_ == 0) {
        average_price_ = 0.0;
        return;
    }
    
    double total_price = 0.0;
    for (const auto& item : all_items_) {
        if (item) {
            total_price += item->getBasePrice();
        }
    }
    
    average_price_ = total_price / total_items_;
}

double Menu::calculateTotalValue() const {
    double total = 0.0;
    for (const auto& item : all_items_) {
        if (item) {
            total += item->getBasePrice();
        }
    }
    return total;
}

MenuItem::Category Menu::getMostPopularCategory() const {
    MenuItem::Category most_popular = MenuItem::Category::MAIN_COURSE;
    size_t max_count = 0;
    
    for (const auto& pair : items_by_category_) {
        if (pair.second.size() > max_count) {
            max_count = pair.second.size();
            most_popular = pair.first;
        }
    }
    
    return most_popular;
}

void Menu::displayByCategory() const {
    std::cout << "\n=== MENU: " << menu_name_ << " ===" << std::endl;
    
    for (const auto& pair : items_by_category_) {
        const auto& category = pair.first;
        const auto& items = pair.second;
        
        if (!items.empty()) {
            // Get category string
            std::string category_name;
            switch (category) {
                case MenuItem::Category::APPETIZER: category_name = "APPETIZERS"; break;
                case MenuItem::Category::MAIN_COURSE: category_name = "MAIN COURSES"; break;
                case MenuItem::Category::DESSERT: category_name = "DESSERTS"; break;
                case MenuItem::Category::BEVERAGE: category_name = "BEVERAGES"; break;
                case MenuItem::Category::SPECIAL: category_name = "SPECIALS"; break;
            }
            
            std::cout << "\n--- " << category_name << " ---" << std::endl;
            for (const auto& item : items) {
                if (item) {
                    std::cout << "  " << *item << std::endl;
                }
            }
        }
    }
}

void Menu::displayAvailableItems() const {
    std::cout << "\n=== AVAILABLE ITEMS ===" << std::endl;
    auto available = getAvailableItems();
    for (const auto& item : available) {
        std::cout << "  " << *item << std::endl;
    }
}

std::string Menu::toString() const {
    std::ostringstream oss;
    oss << "Menu: " << menu_name_;
    if (is_seasonal_) {
        oss << " (Seasonal - " << season_ << ")";
    }
    oss << "\nItems: " << total_items_;
    oss << std::fixed << std::setprecision(2);
    oss << ", Average Price: $" << average_price_;
    return oss.str();
}

std::ostream& operator<<(std::ostream& os, const Menu& menu) {
    os << menu.toString();
    return os;
}