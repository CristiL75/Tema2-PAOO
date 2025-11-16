#include "Item5Examples.h"
#include <iostream>
#include <vector>
#include <utility>

// Static member definitions
int TrackedReservation::construction_count_ = 0;
int TrackedReservation::copy_count_ = 0;
int TrackedReservation::assignment_count_ = 0;
int TrackedReservation::destruction_count_ = 0;

// Item 6 static member definition
RestaurantManager* RestaurantManager::instance_ = nullptr;

void demonstrateCompilerGeneratedFunctions() {
    std::cout << "\n=========================================" << std::endl;
    std::cout << "COMPILER-GENERATED FUNCTIONS DEMONSTRATION" << std::endl;
    std::cout << "=========================================" << std::endl;
    
    std::cout << "\nItem 5 Key Concept: C++ silently generates functions for you!" << std::endl;
    std::cout << "When you don't provide them, compiler creates:" << std::endl;
    std::cout << "- Default constructor (if no constructors exist)" << std::endl;
    std::cout << "- Copy constructor" << std::endl;
    std::cout << "- Copy assignment operator" << std::endl;
    std::cout << "- Destructor" << std::endl;
    std::cout << "- Move constructor & assignment (C++11+)" << std::endl;
    
    // Example 1: SimpleOrder gets everything from compiler
    std::cout << "\n1. SimpleOrder - Compiler generates ALL functions:" << std::endl;
    {
        std::cout << "   Creating order1 with default constructor..." << std::endl;
        SimpleOrder order1;  // Default constructor (compiler-generated)
        order1.order_id = 100;
        order1.customer_name = "John Doe";
        order1.total_amount = 25.99;
        
        std::cout << "   Creating order2 via copy constructor..." << std::endl;
        SimpleOrder order2 = order1;  // Copy constructor (compiler-generated)
        
        std::cout << "   Creating order3 and assigning..." << std::endl;
        SimpleOrder order3;  // Default constructor
        order3 = order1;     // Copy assignment operator (compiler-generated)
        
        std::cout << "   order1: ID=" << order1.order_id << ", Customer=" << order1.customer_name << std::endl;
        std::cout << "   order2: ID=" << order2.order_id << ", Customer=" << order2.customer_name << std::endl;
        std::cout << "   order3: ID=" << order3.order_id << ", Customer=" << order3.customer_name << std::endl;
        
        // Destructors called automatically when scope ends (compiler-generated)
        std::cout << "   Exiting scope - destructors will be called..." << std::endl;
    }
    
    // Example 2: Tracked functions to see what happens
    std::cout << "\n2. TrackedReservation - Explicit versions with logging:" << std::endl;
    TrackedReservation::resetStatistics();
    
    {
        std::cout << "   Creating reservation1..." << std::endl;
        TrackedReservation res1;  // Default constructor
        res1.reservation_id = 1;
        res1.customer_name = "Alice Smith";
        res1.table_info = "Table 5";
        
        std::cout << "   Creating reservation2 via copy..." << std::endl;
        TrackedReservation res2 = res1;  // Copy constructor
        
        std::cout << "   Creating reservation3..." << std::endl;
        TrackedReservation res3;  // Default constructor
        
        std::cout << "   Assigning res1 to res3..." << std::endl;
        res3 = res1;  // Copy assignment operator
        
        std::cout << "   Creating vector of reservations (causes copies)..." << std::endl;
        std::vector<TrackedReservation> reservations;
        reservations.push_back(res1);  // Copy into vector
        reservations.push_back(res2);  // Copy into vector
        
        std::cout << "   Current statistics:" << std::endl;
        TrackedReservation::printStatistics();
        
        std::cout << "   Exiting scope - destructors will be called..." << std::endl;
    }
    
    std::cout << "   Final statistics after scope exit:" << std::endl;
    TrackedReservation::printStatistics();
}

void demonstrateCompilerLimitations() {
    std::cout << "\n====================================" << std::endl;
    std::cout << "WHEN COMPILER REFUSES TO GENERATE" << std::endl;
    std::cout << "====================================" << std::endl;
    
    std::cout << "\nCompiler CANNOT generate copy constructor or assignment operator when:" << std::endl;
    std::cout << "- Class has const members" << std::endl;
    std::cout << "- Class has reference members" << std::endl;
    std::cout << "- Base class has inaccessible copy operations" << std::endl;
    
    std::cout << "\nExample: ProblematicOrder with const and reference members" << std::endl;
    
    std::string customer1 = "Bob Wilson";
    std::string customer2 = "Carol Brown";
    
    std::cout << "   Creating order1..." << std::endl;
    ProblematicOrder order1(101, customer1);
    
    std::cout << "   Creating order2..." << std::endl;
    ProblematicOrder order2(102, customer2);
    
    std::cout << "   order1: ID=" << order1.getOrderId() 
              << ", Customer=" << order1.getCustomerName() << std::endl;
    std::cout << "   order2: ID=" << order2.getOrderId() 
              << ", Customer=" << order2.getCustomerName() << std::endl;
    
    std::cout << "\n   ❌ The following would cause COMPILER ERRORS:" << std::endl;
    std::cout << "   ProblematicOrder order3 = order1;  // Error: can't copy const member" << std::endl;
    std::cout << "   order2 = order1;                   // Error: can't assign to const/reference" << std::endl;
    
    // Uncommenting these lines would cause compilation to fail:
    // ProblematicOrder order3 = order1;  // COMPILER ERROR!
    // order2 = order1;                   // COMPILER ERROR!
}

void demonstrateExplicitControl() {
    std::cout << "\n==============================" << std::endl;
    std::cout << "EXPLICIT CONTROL WITH C++11" << std::endl;
    std::cout << "==============================" << std::endl;
    
    std::cout << "\nC++11 allows explicit control with = default and = delete" << std::endl;
    std::cout << "= default: explicitly request compiler-generated function" << std::endl;
    std::cout << "= delete:  explicitly prevent function from being used" << std::endl;
    
    std::cout << "\nControlledMenuItem example:" << std::endl;
    
    std::cout << "   Creating item1 with default constructor..." << std::endl;
    ControlledMenuItem item1;  // = default constructor
    
    std::cout << "   Creating item2 with custom constructor..." << std::endl;
    ControlledMenuItem item2(1, "Pizza Margherita", 12.99);
    
    std::cout << "   Creating item3 via copy constructor..." << std::endl;
    ControlledMenuItem item3 = item2;  // = default copy constructor
    
    std::cout << "   Creating item4 via move constructor..." << std::endl;
    ControlledMenuItem item4 = std::move(item3);  // = default move constructor
    
    std::cout << "   item2: ID=" << item2.getId() << ", Name=" << item2.getName() 
              << ", Price=$" << item2.getPrice() << std::endl;
    std::cout << "   item4: ID=" << item4.getId() << ", Name=" << item4.getName() 
              << ", Price=$" << item4.getPrice() << std::endl;
    
    std::cout << "\n   ✅ The following operations work:" << std::endl;
    std::cout << "   ControlledMenuItem item5 = item2;      // Copy construction" << std::endl;
    std::cout << "   ControlledMenuItem item6 = std::move(item2); // Move construction" << std::endl;
    std::cout << "   item5 = std::move(item6);              // Move assignment" << std::endl;
    
    ControlledMenuItem item5 = item2;
    ControlledMenuItem item6 = std::move(item2);
    item5 = std::move(item6);
    
    std::cout << "\n   ❌ But this would cause COMPILER ERROR:" << std::endl;
    std::cout << "   item5 = item4;  // Error: copy assignment deleted!" << std::endl;
    
    // This would cause compilation error:
    // item5 = item4;  // COMPILER ERROR - copy assignment deleted!
}

void demonstrateRuleOfFive() {
    std::cout << "\n============================" << std::endl;
    std::cout << "RULE OF THREE/FIVE" << std::endl;
    std::cout << "============================" << std::endl;
    
    std::cout << "\nRule of Three: If you define one of destructor, copy constructor," << std::endl;
    std::cout << "or copy assignment operator, you should define all three." << std::endl;
    std::cout << "\nRule of Five (C++11): Add move constructor and move assignment." << std::endl;
    
    std::cout << "\nResourceOwningTable demonstrates proper Rule of Five:" << std::endl;
    
    {
        std::cout << "\n   Creating table1..." << std::endl;
        ResourceOwningTable table1("MainTable", 5);
        
        std::cout << "   Creating table2 via copy constructor..." << std::endl;
        ResourceOwningTable table2 = table1;  // Copy constructor (deep copy)
        
        std::cout << "   Creating table3..." << std::endl;
        ResourceOwningTable table3("TempTable", 3);
        
        std::cout << "   Assigning table1 to table3..." << std::endl;
        table3 = table1;  // Copy assignment operator
        
        std::cout << "   Creating table4 via move constructor..." << std::endl;
        ResourceOwningTable table4 = std::move(table2);  // Move constructor (efficient)
        
        std::cout << "   Creating table5 and move assigning..." << std::endl;
        ResourceOwningTable table5("AnotherTable", 2);
        table5 = std::move(table3);  // Move assignment operator
        
        std::cout << "\n   Checking final states:" << std::endl;
        std::cout << "   table1: " << table1.getName() << " (size: " << table1.getSize() << ")" << std::endl;
        std::cout << "   table4: " << table4.getName() << " (size: " << table4.getSize() << ")" << std::endl;
        std::cout << "   table5: " << table5.getName() << " (size: " << table5.getSize() << ")" << std::endl;
        
        std::cout << "\n   Data verification:" << std::endl;
        std::cout << "   table1[0] = " << table1.getData(0) << ", table1[2] = " << table1.getData(2) << std::endl;
        std::cout << "   table4[0] = " << table4.getData(0) << ", table4[2] = " << table4.getData(2) << std::endl;
        
        std::cout << "\n   Exiting scope - all destructors will be called..." << std::endl;
    }
    std::cout << "   All tables destroyed properly!" << std::endl;
}

void demonstrateBaseClassEffects() {
    std::cout << "\n===========================" << std::endl;
    std::cout << "BASE CLASS EFFECTS" << std::endl;
    std::cout << "===========================" << std::endl;
    
    std::cout << "\nWhen base class has inaccessible copy operations," << std::endl;
    std::cout << "derived class cannot get compiler-generated copy functions." << std::endl;
    
    std::cout << "\nBaseEquipment has private copy operations:" << std::endl;
    std::cout << "KitchenEquipment cannot be copied!" << std::endl;
    
    std::cout << "\n   Creating oven1..." << std::endl;
    KitchenEquipment oven1("Industrial Oven", 5000);
    
    std::cout << "   Creating fryer1..." << std::endl;
    KitchenEquipment fryer1("Deep Fryer", 3000);
    
    std::cout << "   oven1: " << oven1.getName() << " (" << oven1.getPowerRating() << "W)" << std::endl;
    std::cout << "   fryer1: " << fryer1.getName() << " (" << fryer1.getPowerRating() << "W)" << std::endl;
    
    std::cout << "\n   ❌ The following would cause COMPILER ERRORS:" << std::endl;
    std::cout << "   KitchenEquipment oven2 = oven1;  // Error: base class copy inaccessible" << std::endl;
    std::cout << "   fryer1 = oven1;                  // Error: base class assignment inaccessible" << std::endl;
    
    // These would cause compilation errors:
    // KitchenEquipment oven2 = oven1;  // COMPILER ERROR!
    // fryer1 = oven1;                  // COMPILER ERROR!
    
    std::cout << "\n   ✅ But you can still create objects normally:" << std::endl;
    std::cout << "   KitchenEquipment oven2(\"Small Oven\", 1500);  // This works fine" << std::endl;
    
    KitchenEquipment oven2("Small Oven", 1500);
    std::cout << "   oven2: " << oven2.getName() << " (" << oven2.getPowerRating() << "W)" << std::endl;
}