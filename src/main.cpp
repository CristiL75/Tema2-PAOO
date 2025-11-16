#include "Restaurant.h"
#include "Customer.h"
#include "Table.h"
#include "Reservation.h"
#include "DateTime.h"
#include "Menu.h"
#include "RestaurantLicense.h"
#include "BadExamples.h"
#include <iostream>
#include <memory>
#include <vector>

/**
 * Restaurant Reservation System Demo
 * Demonstrating Item 4, 5 & 6 from "Effective C++"
 * 
 * Item 4: "Make sure that objects are initialized before they're used"
 * Item 5: "Know what functions C++ silently writes and calls"
 * Item 6: "Explicitly disallow the use of compiler generated functions you do not want"
 * 
 * This application shows these concepts through REAL restaurant classes:
 * 1. Proper member initialization lists
 * 2. Static member initialization
 * 3. Const member initialization
 * 4. Container initialization
 * 5. Smart pointer initialization
 * 6. Object composition initialization
 * 7. Compiler-generated function control
 * 8. Explicit copy prevention where needed
 */

void demonstrateProperInitialization() {
    std::cout << "\n===========================================" << std::endl;
    std::cout << "DEMONSTRATING PROPER INITIALIZATION (GOOD)" << std::endl;
    std::cout << "===========================================" << std::endl;

    // 1. DateTime initialization - demonstrates const member initialization
    std::cout << "\n1. DateTime Proper Initialization:" << std::endl;
    DateTime reservation_date(2025, 11, 20, 19, 30);  // Member initialization list used
    std::cout << "   Reservation date: " << reservation_date << std::endl;
    std::cout << "   DateTime instance count: " << DateTime::getInstanceCount() << std::endl;

    // 2. Restaurant initialization - demonstrates complex object initialization
    std::cout << "\n2. Restaurant Proper Initialization:" << std::endl;
    Restaurant restaurant("La Bella Vista", "123 Main Street", "+1-555-FOOD", 11, 23);
    std::cout << "   " << restaurant.getName() << " created successfully" << std::endl;
    std::cout << "   Total restaurants created: " << Restaurant::getRestaurantCount() << std::endl;

    restaurant.openForBusiness();

    // 3. Customer initialization - demonstrates string and primitive initialization
    std::cout << "\n3. Customer Proper Initialization:" << std::endl;
    auto customer1 = restaurant.addCustomer("Maria Rodriguez", "+1-555-1234", "maria@email.com");
    auto customer2 = restaurant.addCustomer("John Smith", "+1-555-5678");
    auto customer3 = restaurant.addCustomer("Anna Chen", "", "anna@email.com");

    std::cout << "   " << *customer1 << std::endl;
    std::cout << "   " << *customer2 << std::endl;
    std::cout << "   " << *customer3 << std::endl;

    // 4. Reservation initialization - demonstrates complex dependency initialization
    std::cout << "\n4. Reservation Proper Initialization:" << std::endl;
    DateTime dinner_time(2025, 11, 20, 19, 0);
    
    auto reservation1 = restaurant.makeReservation(customer1, dinner_time, 4, 120, "Anniversary dinner - need quiet table");
    auto reservation2 = restaurant.makeReservation(customer2, DateTime(2025, 11, 20, 20, 0), 2);
    auto reservation3 = restaurant.makeReservation(customer3, DateTime(2025, 11, 20, 18, 30), 6, 90, "Birthday celebration");

    if (reservation1) {
        std::cout << "   " << *reservation1 << std::endl;
        reservation1->confirmReservation();
        std::cout << "   Reservation confirmed!" << std::endl;
    }

    if (reservation2) {
        std::cout << "   " << *reservation2 << std::endl;
    }

    if (reservation3) {
        std::cout << "   " << *reservation3 << std::endl;
    }

    // 5. Display current state
    std::cout << "\n5. Restaurant State After Proper Initialization:" << std::endl;
    std::cout << "   Total tables: " << restaurant.getTotalTables() << std::endl;
    std::cout << "   Total customers: " << restaurant.getTotalCustomers() << std::endl;
    std::cout << "   Total reservations made: " << restaurant.getTotalReservations() << std::endl;

    // 6. Demonstrate container initialization (vectors, maps are properly initialized)
    std::cout << "\n6. Container Initialization Working:" << std::endl;
    auto active_reservations = restaurant.getActiveReservations();
    std::cout << "   Active reservations: " << active_reservations.size() << std::endl;
    
    DateTime today(2025, 11, 20);
    auto today_reservations = restaurant.getReservationsForDate(today);
    std::cout << "   Today's reservations: " << today_reservations.size() << std::endl;

    // 7. Demonstrate seating and completion
    std::cout << "\n7. Reservation Lifecycle:" << std::endl;
    if (reservation1) {
        restaurant.seatReservation(reservation1->getReservationId());
        std::cout << "   Reservation " << reservation1->getReservationId() << " seated" << std::endl;
        
        restaurant.completeReservation(reservation1->getReservationId());
        std::cout << "   Reservation " << reservation1->getReservationId() << " completed" << std::endl;
        std::cout << "   Customer loyalty points: " << customer1->getLoyaltyPoints() << std::endl;
    }
}

void demonstrateImproperInitialization() {
    std::cout << "\n=============================================" << std::endl;
    std::cout << "DEMONSTRATING IMPROPER INITIALIZATION (BAD)" << std::endl;
    std::cout << "=============================================" << std::endl;

    std::cout << "\nNOTE: The following examples show what NOT to do!" << std::endl;
    std::cout << "These would cause undefined behavior in real applications.\n" << std::endl;

    // WARNING: This code demonstrates BAD practices!
    // In a real application, this would cause undefined behavior
    
    std::cout << "1. Bad Customer Initialization:" << std::endl;
    std::cout << "   Creating BadCustomer with uninitialized members..." << std::endl;
    
    // This would create an object with undefined member values:
    BadCustomer bad_customer("Test Customer");
    
    std::cout << "   Problem: customer_id, loyalty_points, and is_vip are uninitialized!" << std::endl;
    std::cout << "   Accessing these members would cause undefined behavior." << std::endl;
    std::cout << "   Values could be random garbage from memory." << std::endl;

    std::cout << "\n2. Bad Table Initialization:" << std::endl;
    std::cout << "   Creating BadTable with wrong initialization order..." << std::endl;
    std::cout << "   Problem: table_info tries to use table_number before it's initialized!" << std::endl;
    std::cout << "   This causes undefined behavior in the constructor." << std::endl;

    std::cout << "\n3. Bad Reservation Initialization:" << std::endl;
    std::cout << "   Creating BadReservation with assignment instead of initialization..." << std::endl;
    std::cout << "   Problem: Creates temporary objects, then assigns them." << std::endl;
    std::cout << "   This is inefficient and doesn't work with const members." << std::endl;

    std::cout << "\n4. Static Member Problems:" << std::endl;
    std::cout << "   BadRestaurant class has static member declared but not defined." << std::endl;
    std::cout << "   This would cause a linker error when trying to use it." << std::endl;

    std::cout << "\n5. Const Member Problems:" << std::endl;
    std::cout << "   BadDateTime tries to have const member without initialization." << std::endl;
    std::cout << "   This causes a compiler error - const members must be initialized!" << std::endl;
}

void demonstrateItemFourPrinciples() {
    std::cout << "\n==========================================" << std::endl;
    std::cout << "ITEM 4 KEY PRINCIPLES DEMONSTRATION" << std::endl;
    std::cout << "==========================================" << std::endl;

    std::cout << "\nEffective C++ Item 4 teaches us to:" << std::endl;
    
    std::cout << "\n1. ALWAYS use member initialization lists:" << std::endl;
    std::cout << "   ✓ DateTime(int year, int month, int day) : year_(year), month_(month), day_(day) {}" << std::endl;
    std::cout << "   ✗ DateTime(int year, int month, int day) { year_ = year; month_ = month; day_ = day; }" << std::endl;

    std::cout << "\n2. Initialize members in DECLARATION ORDER:" << std::endl;
    std::cout << "   ✓ Members are initialized in the order they appear in the class declaration" << std::endl;
    std::cout << "   ✗ Don't rely on initialization list order - it's ignored!" << std::endl;

    std::cout << "\n3. Initialize ALL members, especially primitives:" << std::endl;
    std::cout << "   ✓ int loyalty_points_(0), bool is_vip_(false)" << std::endl;
    std::cout << "   ✗ Leaving int, bool, float, pointer members uninitialized" << std::endl;

    std::cout << "\n4. Initialize const and reference members in initialization list:" << std::endl;
    std::cout << "   ✓ const int customer_id_(next_id++)" << std::endl;
    std::cout << "   ✗ Trying to assign to const members in constructor body" << std::endl;

    std::cout << "\n5. Define static members outside the class:" << std::endl;
    std::cout << "   ✓ int Customer::next_customer_id_ = 1000; // In .cpp file" << std::endl;
    std::cout << "   ✗ Declaring static members without defining them" << std::endl;

    std::cout << "\n6. Use initialization for better performance:" << std::endl;
    std::cout << "   ✓ Initialization avoids temporary object creation" << std::endl;
    std::cout << "   ✗ Assignment creates temporaries, then assigns them" << std::endl;

    std::cout << "\n7. Be careful with object dependencies:" << std::endl;
    std::cout << "   ✓ Initialize objects that don't depend on others first" << std::endl;
    std::cout << "   ✗ Using members that haven't been initialized yet" << std::endl;
}

void demonstrateStaticInitialization() {
    std::cout << "\n=================================" << std::endl;
    std::cout << "STATIC INITIALIZATION EXAMPLES" << std::endl;
    std::cout << "=================================" << std::endl;

    std::cout << "\nStatic members are initialized once, when first accessed:" << std::endl;
    
    std::cout << "\nBefore creating any objects:" << std::endl;
    std::cout << "   DateTime instances: " << DateTime::getInstanceCount() << std::endl;
    std::cout << "   Restaurant count: " << Restaurant::getRestaurantCount() << std::endl;
    std::cout << "   Table count: " << Table::getTotalTables() << std::endl;

    {
        DateTime dt1(2025, 11, 15);
        DateTime dt2(2025, 12, 25);
        Restaurant rest1("Test Restaurant 1", "Address 1", "Phone 1");
        Restaurant rest2("Test Restaurant 2", "Address 2", "Phone 2");

        std::cout << "\nAfter creating objects:" << std::endl;
        std::cout << "   DateTime instances: " << DateTime::getInstanceCount() << std::endl;
        std::cout << "   Restaurant count: " << Restaurant::getRestaurantCount() << std::endl;
        std::cout << "   Table count: " << Table::getTotalTables() << std::endl;
    }

    std::cout << "\nAfter objects go out of scope:" << std::endl;
    std::cout << "   DateTime instances: " << DateTime::getInstanceCount() << std::endl;
    std::cout << "   Restaurant count: " << Restaurant::getRestaurantCount() << std::endl;
    std::cout << "   Table count: " << Table::getTotalTables() << std::endl;
}

void demonstrateMenuInitialization() {
    std::cout << "\n===============================" << std::endl;
    std::cout << "MENU SYSTEM INITIALIZATION" << std::endl;
    std::cout << "===============================" << std::endl;

    std::cout << "\nDemonstrating advanced initialization patterns with Menu classes:" << std::endl;
    
    // 1. Menu initialization - demonstrates container initialization
    std::cout << "\n1. Menu Initialization:" << std::endl;
    Menu dinner_menu("Dinner Menu", false);
    Menu seasonal_menu("Holiday Specials", true, "Winter 2025");
    
    std::cout << "   " << dinner_menu << std::endl;
    std::cout << "   " << seasonal_menu << std::endl;
    std::cout << "   Total menus created: " << Menu::getMenuCount() << std::endl;

    // 2. MenuItem initialization - demonstrates multiple constructor types
    std::cout << "\n2. MenuItem Initialization Examples:" << std::endl;
    
    // Primary constructor with full initialization
    auto caesar_salad = std::make_shared<MenuItem>(
        "Caesar Salad",
        "Fresh romaine lettuce with parmesan cheese and croutons",
        MenuItem::Category::APPETIZER,
        12.99,
        150,        // calories
        10,         // prep time
        true,       // vegetarian
        false,      // not vegan
        false       // contains gluten
    );
    
    // Secondary constructor for simple items
    auto pasta = std::make_shared<MenuItem>(
        "Spaghetti Carbonara",
        MenuItem::Category::MAIN_COURSE,
        18.99
    );
    
    // Complex initialization with allergens
    auto salmon = std::make_shared<MenuItem>(
        "Grilled Salmon",
        "Atlantic salmon with herb butter and seasonal vegetables",
        MenuItem::Category::MAIN_COURSE,
        24.99,
        380,
        20,
        false,  // not vegetarian
        false,  // not vegan
        true    // gluten free
    );
    
    salmon->addAllergen("Fish");
    salmon->addAllergen("Dairy");
    
    std::cout << "   " << *caesar_salad << std::endl;
    std::cout << "   " << *pasta << std::endl;
    std::cout << "   " << *salmon << std::endl;

    // 3. Add items to menu - demonstrates container population
    std::cout << "\n3. Populating Menu with Items:" << std::endl;
    
    dinner_menu.addMenuItem(caesar_salad);
    dinner_menu.addMenuItem(pasta);
    dinner_menu.addMenuItem(salmon);
    
    // Add more items for variety
    auto tiramisu = std::make_shared<MenuItem>(
        "Tiramisu",
        "Classic Italian dessert with coffee and mascarpone",
        MenuItem::Category::DESSERT,
        8.99,
        320,
        5,
        true,   // vegetarian
        false,  // not vegan
        false   // contains gluten
    );
    tiramisu->addAllergen("Dairy");
    tiramisu->addAllergen("Eggs");
    tiramisu->addAllergen("Gluten");
    
    auto wine = std::make_shared<MenuItem>(
        "House Red Wine",
        MenuItem::Category::BEVERAGE,
        7.99
    );
    
    dinner_menu.addMenuItem(tiramisu);
    dinner_menu.addMenuItem(wine);
    
    std::cout << "   Added " << dinner_menu.getTotalItems() << " items to dinner menu" << std::endl;
    std::cout << "   Menu average price: $" << dinner_menu.getAveragePrice() << std::endl;

    // 4. Demonstrate menu functionality
    std::cout << "\n4. Menu Operations:" << std::endl;
    
    auto vegetarian_items = dinner_menu.getVegetarianItems();
    std::cout << "   Vegetarian items: " << vegetarian_items.size() << std::endl;
    
    auto affordable_items = dinner_menu.getItemsUnder(15.00);
    std::cout << "   Items under $15: " << affordable_items.size() << std::endl;
    
    auto appetizers = dinner_menu.getItemsByCategory(MenuItem::Category::APPETIZER);
    std::cout << "   Appetizers available: " << appetizers.size() << std::endl;

    // 5. Display complete menu
    std::cout << "\n5. Complete Menu Display:" << std::endl;
    dinner_menu.displayByCategory();

    // 6. Demonstrate proper cleanup and static counting
    std::cout << "\n6. Static Member Tracking:" << std::endl;
    std::cout << "   Current MenuItem ID counter: " << MenuItem::getNextItemId() << std::endl;
    std::cout << "   Current Menu count: " << Menu::getMenuCount() << std::endl;
}

void demonstrateItem6Principles() {
    std::cout << "\n==========================================" << std::endl;
    std::cout << "ITEM 6: Explicitly disallow compiler-generated functions you do not want" << std::endl;
    std::cout << "==========================================" << std::endl;
    
    std::cout << "\nItem 6 Core Principle:" << std::endl;
    std::cout << "When you don't want the compiler to generate certain functions," << std::endl;
    std::cout << "explicitly prevent their generation to avoid misuse." << std::endl;
    
    demonstrateItem6NonCopyableClasses();
    demonstrateItem6Techniques();
    demonstrateItem6SingletonPattern();
    
    std::cout << "\n===========================================" << std::endl;
    std::cout << "EXISTING CLASSES WITH ITEM 6 APPLIED" << std::endl;
    std::cout << "===========================================" << std::endl;
    
    std::cout << "\nOur Restaurant system already uses Item 6:" << std::endl;
    std::cout << "Restaurant class - cannot be copied (restaurants are unique)" << std::endl;
    std::cout << "Table class - cannot be copied (tables are physical objects)" << std::endl;
    std::cout << "Customer class - can be copied (customers can have multiple accounts)" << std::endl;
    std::cout << "Reservation class - can be copied (for backup/history purposes)" << std::endl;
    
    std::cout << "\nTrying to copy a Restaurant would cause COMPILE ERROR:" << std::endl;
    std::cout << "Restaurant rest1(\"Test\", \"Address\", \"Phone\");" << std::endl;
    std::cout << "// Restaurant rest2 = rest1;  // ERROR: copy constructor deleted" << std::endl;
    std::cout << "// Restaurant rest3; rest3 = rest1; // ERROR: assignment deleted" << std::endl;
    
    std::cout << "\nTrying to copy a Table would cause COMPILE ERROR:" << std::endl;
    std::cout << "Table table1(1, 4, Table::Type::REGULAR);" << std::endl;
    std::cout << "// Table table2 = table1;  // ERROR: copy constructor deleted" << std::endl;
    std::cout << "// Table table3(2, 2); table3 = table1; // ERROR: assignment deleted" << std::endl;
}

void demonstrateItem5CompilerGeneratedFunctions() {
    std::cout << "\n==========================================" << std::endl;
    std::cout << "ITEM 5: What functions C++ silently writes and calls" << std::endl;
    std::cout << "==========================================" << std::endl;
    
    std::cout << "\nItem 5 Core Principle:" << std::endl;
    std::cout << "C++ compiler automatically generates functions for you if you don't provide them:" << std::endl;
    std::cout << "- Default constructor (if no other constructors exist)" << std::endl;
    std::cout << "- Copy constructor" << std::endl;
    std::cout << "- Copy assignment operator" << std::endl;
    std::cout << "- Destructor" << std::endl;
    std::cout << "- Move constructor & assignment (C++11+)" << std::endl;
    
    std::cout << "\n===========================================" << std::endl;
    std::cout << "REAL RESTAURANT CLASSES DEMONSTRATION" << std::endl;
    std::cout << "===========================================" << std::endl;
    
    // Customer class - HAS custom copy operations
    std::cout << "\n1. CUSTOMER CLASS - Custom copy operations:" << std::endl;
    std::cout << "   Custom copy constructor (deep copy of reservations)" << std::endl;
    std::cout << "   Custom copy assignment (proper reservation management)" << std::endl;
    std::cout << "   Custom destructor (cleanup)" << std::endl;
    std::cout << "   NO move operations (compiler won't generate due to custom copy)" << std::endl;
    
    auto customer1 = std::make_shared<Customer>("John Doe", "+1-555-1234", "john@example.com");
    std::cout << "   Created customer1: " << customer1->getName() << " (ID: " << customer1->getCustomerId() << ")" << std::endl;
    
    Customer customer2 = *customer1;  // Copy constructor called
    std::cout << "   Copied customer1 to customer2: " << customer2.getName() << " (ID: " << customer2.getCustomerId() << ")" << std::endl;
    
    Customer customer3("Temp", "", "");
    customer3 = customer2;  // Copy assignment called
    std::cout << "   Assigned customer2 to customer3: " << customer3.getName() << " (ID: " << customer3.getCustomerId() << ")" << std::endl;
    
    // Reservation class - RELIES on compiler-generated operations
    std::cout << "\n2. RESERVATION CLASS - Compiler-generated operations:" << std::endl;
    std::cout << "   NO default constructor (we have custom constructor)" << std::endl;
    std::cout << "   Compiler-generated copy constructor (shallow copy safe with shared_ptr)" << std::endl;
    std::cout << "   Compiler-generated copy assignment (shallow copy safe with shared_ptr)" << std::endl;
    std::cout << "   Compiler-generated destructor (smart pointers auto-cleanup)" << std::endl;
    std::cout << "   NO move operations (const members prevent generation)" << std::endl;
    
    DateTime dinner_time(2025, 11, 20, 19, 0);
    auto reservation1 = std::make_shared<Reservation>(customer1, nullptr, dinner_time, 4);
    std::cout << "   Created reservation1: ID=" << reservation1->getReservationId() << " for " << reservation1->getPartySize() << " people" << std::endl;
    
    // This uses compiler-generated copy constructor
    std::shared_ptr<Reservation> reservation2 = std::make_shared<Reservation>(*reservation1);
    std::cout << "   Copied reservation1 to reservation2: ID=" << reservation2->getReservationId() << " for " << reservation2->getPartySize() << " people" << std::endl;
    
    std::cout << "\n   Note: Reservation copy is SAFE because:" << std::endl;
    std::cout << "   - shared_ptr copying just increments reference count" << std::endl;
    std::cout << "   - Multiple reservations can safely point to same customer" << std::endl;
    std::cout << "   - Const members prevent accidental modification" << std::endl;
    
    // DateTime class - compiler generated operations with const members
    std::cout << "\n3. DATETIME CLASS - Mixed compiler behavior:" << std::endl;
    std::cout << "   NO default constructor (we have custom constructor)" << std::endl;
    std::cout << "   Compiler-generated copy constructor (memberwise copy)" << std::endl;
    std::cout << "   NO copy assignment (const members prevent generation)" << std::endl;
    std::cout << "   Compiler-generated destructor (no resources to clean)" << std::endl;
    
    DateTime date1(2025, 11, 20, 19, 30);
    DateTime date2 = date1;  // Copy constructor works
    std::cout << "   Created date1: " << date1 << std::endl;
    std::cout << "   Copied to date2: " << date2 << std::endl;
    std::cout << "   Note: date2 = date1 would FAIL (const members prevent assignment)" << std::endl;
}

int main() {
    std::cout << "========================================" << std::endl;
    std::cout << "RESTAURANT RESERVATION SYSTEM" << std::endl;
    std::cout << "Demonstrating Effective C++ Items:" << std::endl;
    std::cout << "Item 4: \"Make sure objects are initialized before they're used\"" << std::endl;
    std::cout << "Item 5: \"Know what functions C++ silently writes and calls\"" << std::endl;
    std::cout << "========================================" << std::endl;

    try {
        // Show proper initialization techniques
        demonstrateProperInitialization();
        
        // Show what happens with improper initialization
        demonstrateImproperInitialization();
        
        // Explain the key principles
        demonstrateItemFourPrinciples();
        
        // Show static initialization
        demonstrateStaticInitialization();
        
        // Show menu system initialization
        demonstrateMenuInitialization();
        
        // Show Item 5 concepts - compiler generated functions
        demonstrateItem5CompilerGeneratedFunctions();
        
        // Show Item 6 concepts - explicit function control
        demonstrateItem6Principles();

        std::cout << "\n========================================" << std::endl;
        std::cout << "PROGRAM COMPLETED SUCCESSFULLY" << std::endl;
        std::cout << "All Item 4, Item 5 & Item 6 concepts demonstrated!" << std::endl;
        std::cout << "All objects were properly initialized and managed!" << std::endl;
        std::cout << "========================================" << std::endl;

    } catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << std::endl;
        return 1;
    }

    return 0;
}