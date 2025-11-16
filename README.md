# Restaurant Reservation System

## Demonstrarea Item 4, Item 5 și Item 6 din "Effective C++"
### Item 4: "Make sure that objects are initialized before they're used"
### Item 5: "Know what functions C++ silently writes and calls"
### Item 6: "Explicitly disallow the use of compiler generated functions you do not want"

Acest proiect demonstrează principiile fundamentale ale inițializării corecte a obiectelor, funcțiilor generate automat de compilator și controlului explicit al acestor funcții în C++, bazându-se pe Item 4, Item 5 și Item 6 din cartea "Effective C++" de Scott Meyers.

## 📋 Cuprins

- [Despre Proiect](#despre-proiect)
- [Item 4 - Principii Cheie](#item-4---principii-cheie)
- [Item 5 - Principii Cheie](#item-5---principii-cheie)
- [Item 6 - Principii Cheie](#item-6---principii-cheie)
- [Structura Proiectului](#structura-proiectului)
- [Clasele Implementate](#clasele-implementate)
- [Concepte Demonstrate](#concepte-demonstrate)
- [Compilare și Rulare](#compilare-și-rulare)
- [Exemple de Cod](#exemple-de-cod)
- [Probleme Comune](#probleme-comune)

## 🎯 Despre Proiect

Sistemul de Rezervări pentru Restaurant este o aplicație C++ completă care demonstrează tehnicile corecte de inițializare a obiectelor. Aplicația gestionează clienți, mese, rezervări și operațiunile unui restaurant, în timp ce evidențiază toate aspectele importante ale Item 4.

### Caracteristici Principale:
- **Management Clienți**: Adăugare, modificare și urmărire clienți
- **Gestionare Mese**: Diferite tipuri de mese cu proprietăți specifice
- **Sistem Rezervări**: Rezervări complete cu validare și management status
- **Management Restaurant**: Operațiuni zilnice ale restaurantului

## 📚 Item 6 - Principii Cheie

### 1. **Explicit Disallow cu = delete (C++11)**
```cpp
class NonCopyable {
public:
    NonCopyable() = default;
    
    // Explicit interzic copy operations
    NonCopyable(const NonCopyable&) = delete;
    NonCopyable& operator=(const NonCopyable&) = delete;
    
    // Permit move operations (optional)
    NonCopyable(NonCopyable&&) = default;
    NonCopyable& operator=(NonCopyable&&) = default;
};
```

### 2. **Private Declaration (C++98 Compatible)**
```cpp
class NonCopyableOld {
public:
    NonCopyableOld() {}
    
private:
    // Private și nedefinite - nu pot fi apelate
    NonCopyableOld(const NonCopyableOld&);
    NonCopyableOld& operator=(const NonCopyableOld&);
};
```

### 3. **Inheritance-Based Approach**
```cpp
// Clasă de bază pentru obiecte non-copyable
class Uncopyable {
protected:
    Uncopyable() = default;
    ~Uncopyable() = default;
    
private:
    Uncopyable(const Uncopyable&) = delete;
    Uncopyable& operator=(const Uncopyable&) = delete;
};

// Utilizare prin moștenire
class MyClass : private Uncopyable {
    // Automat devine non-copyable
};
```

### 4. **Selective Function Disabling**
```cpp
class Restaurant {
public:
    Restaurant(const std::string& name);
    
    // Permit default constructor
    Restaurant() = default;
    
    // Interzic copy operations (restaurantul este unic)
    Restaurant(const Restaurant&) = delete;
    Restaurant& operator=(const Restaurant&) = delete;
    
    // Permit move operations
    Restaurant(Restaurant&&) = default;
    Restaurant& operator=(Restaurant&&) = default;
    
    // Destructor explicit
    ~Restaurant() = default;
};
```

## 📚 Item 4 - Principii Cheie

### 1. **Utilizarea Member Initialization List**
```cpp
// CORECT ✓
DateTime::DateTime(int year, int month, int day)
    : year_(year),          // Inițializare directă
      month_(month),        
      day_(day)
{
    // Constructor body
}

// GREȘIT ✗
DateTime::DateTime(int year, int month, int day) {
    year_ = year;           // Assignment, nu initialization
    month_ = month;
    day_ = day;
}
```

### 2. **Inițializarea Membrilor Const**
```cpp
class Customer {
private:
    const int customer_id_;  // Trebuie inițializat în initialization list

public:
    Customer(const std::string& name)
        : customer_id_(next_customer_id_++)  // Singura modalitate corectă
    {
        // customer_id_ = 123;  // EROARE: Nu poți asigna const membri
    }
};
```

### 3. **Ordinea Inițializării**
```cpp
class Table {
private:
    int table_number_;      // Se inițializează primul (ordinea declarării)
    int capacity_;          // Se inițializează al doilea
    std::string info_;      // Se inițializează al treilea

public:
    Table(int num, int cap)
        : table_number_(num),               // Ordinea din initialization list
          capacity_(cap),                   // nu contează - se folosește
          info_("Table " + std::to_string(table_number_))  // ordinea declarării!
    {
    }
};
```

### 4. **Inițializarea Static Members**
```cpp
// În header (.h)
class DateTime {
    static int instance_count_;  // Doar declarare
};

// În implementation (.cpp) - OBLIGATORIU!
int DateTime::instance_count_ = 0;  // Definire și inițializare
```

## � Item 5 - Principii Cheie

### 1. **Funcțiile Generate Automat de Compilator**
```cpp
// Dacă nu definești aceste funcții, compilatorul le generează automat:
class SimpleRestaurant {
public:
    SimpleRestaurant();                                    // Default constructor
    SimpleRestaurant(const SimpleRestaurant& other);      // Copy constructor
    SimpleRestaurant& operator=(const SimpleRestaurant& other); // Copy assignment
    ~SimpleRestaurant();                                   // Destructor
    
    // În C++11 și mai nou:
    SimpleRestaurant(SimpleRestaurant&& other);           // Move constructor
    SimpleRestaurant& operator=(SimpleRestaurant&& other); // Move assignment
};
```

### 2. **Când Compilatorul REFUZĂ să Genereze Funcții**
```cpp
class ProblematicClass {
private:
    const int id_;              // Const member
    std::string& name_ref_;     // Reference member
    
public:
    ProblematicClass(int id, std::string& name) : id_(id), name_ref_(name) {}
    
    // Compilatorul NU va genera:
    // - Copy assignment operator (din cauza const și reference membri)
    // - Default constructor (avem constructor cu parametri)
};
```

### 3. **Controlul Explicit al Funcțiilor Generate**
```cpp
class ExplicitControlClass {
public:
    // Explicit request generation (C++11)
    ExplicitControlClass() = default;
    ExplicitControlClass(const ExplicitControlClass&) = default;
    
    // Explicit forbid generation
    ExplicitControlClass& operator=(const ExplicitControlClass&) = delete;
    ExplicitControlClass(ExplicitControlClass&&) = delete;
};
```

### 4. **Rule of Three/Five**
```cpp
// Rule of Three: Dacă ai nevoie de unul, probabil ai nevoie de toate trei
class ResourceManager {
public:
    ~ResourceManager();                              // Destructor
    ResourceManager(const ResourceManager& other);  // Copy constructor
    ResourceManager& operator=(const ResourceManager& other); // Copy assignment
    
    // Rule of Five (C++11) - adaugă move semantics:
    ResourceManager(ResourceManager&& other) noexcept;      // Move constructor
    ResourceManager& operator=(ResourceManager&& other) noexcept; // Move assignment
};
```

## �📁 Structura Proiectului

```
tema2paoo/
├── include/                 # Header files
│   ├── DateTime.h          # Clasă pentru data și ora
│   ├── Customer.h          # Clasă pentru clienți
│   ├── Table.h             # Clasă pentru mese
│   ├── Reservation.h       # Clasă pentru rezervări
│   ├── Restaurant.h        # Clasă principală restaurant
│   ├── Menu.h              # Clasă pentru meniu și items
│   ├── Item5Examples.h     # Demonstrarea Item 5 - funcții generate automat
│   ├── RestaurantLicense.h # Demonstrarea Item 6 - interzicerea funcțiilor
│   └── BadExamples.h       # Exemple de inițializare greșită
├── src/                     # Source files
│   ├── DateTime.cpp        # Implementare DateTime
│   ├── Customer.cpp        # Implementare Customer
│   ├── Table.cpp           # Implementare Table
│   ├── Reservation.cpp     # Implementare Reservation
│   ├── Restaurant.cpp      # Implementare Restaurant
│   ├── Menu.cpp            # Implementare Menu
│   ├── Item5Examples.cpp   # Implementare demonstrări Item 5
│   ├── RestaurantLicense.cpp # Implementare demonstrări Item 6
│   └── main.cpp            # Aplicația principală
├── build/                   # Build directory (generat)
├── CMakeLists.txt          # CMake build configuration
├── Makefile               # Make build configuration
└── README.md              # Această documentație
```

## 🏗️ Clasele Implementate

### 1. **DateTime**
```cpp
class DateTime {
private:
    const int year_;        // Const member - inițializare obligatorie
    int month_, day_, hour_, minute_;
    static int instance_count_;  // Static counter

public:
    DateTime(int year = 2025, int month = 1, int day = 1, 
             int hour = 0, int minute = 0);
    // Demonstrează: const member initialization, static tracking
};
```

### 2. **Customer**
```cpp
class Customer {
private:
    const int customer_id_;           // Const member - ID unic
    std::string name_, phone_, email_; // String initialization
    std::vector<std::shared_ptr<Reservation>> reservations_; // Container init
    int loyalty_points_;              // Primitive initialization
    bool is_vip_;                     // Boolean initialization

public:
    Customer(const std::string& name, 
             const std::string& phone = "", 
             const std::string& email = "");
    // Demonstrează: mixed member types initialization
};
```

### 3. **Table**
```cpp
class Table {
private:
    const int table_number_;          // Immutable table number
    const int capacity_;              // Immutable capacity
    const Type type_;                 // Enum initialization
    Status status_;                   // Mutable status
    std::shared_ptr<Reservation> current_reservation_;  // Smart pointer init

public:
    Table(int table_number, int capacity, 
          Type type = Type::REGULAR,
          bool has_high_chairs = false,
          bool is_accessible = false);
    // Demonstrează: const members, enums, smart pointers
};
```

### 4. **Reservation**
```cpp
class Reservation {
private:
    const int reservation_id_;        // Unique ID
    std::shared_ptr<Customer> customer_;     // Smart pointer to customer
    std::shared_ptr<Table> table_;          // Smart pointer to table
    const DateTime reservation_time_;        // Object composition
    const int party_size_;           // Immutable party size

public:
    Reservation(std::shared_ptr<Customer> customer,
                std::shared_ptr<Table> table,
                const DateTime& reservation_time,
                int party_size,
                int duration_minutes = 120,
                const std::string& special_requests = "");
    // Demonstrează: complex object composition, smart pointers
};
```

### 5. **Restaurant**
```cpp
class Restaurant {
private:
    const std::string name_, address_, phone_;  // Immutable properties
    std::vector<std::unique_ptr<Table>> tables_;        // Container of objects
    std::map<int, std::shared_ptr<Customer>> customers_; // Map initialization
    std::vector<std::shared_ptr<Reservation>> reservations_; // Vector init

public:
    Restaurant(const std::string& name,
               const std::string& address,
               const std::string& phone,
               int opening_hour = 10,
               int closing_hour = 22);
    // Demonstrează: complex container initialization
};
```

## 💡 Concepte Demonstrate

### ✅ **Item 6 - Controlul Explicit al Funcțiilor Generate**

1. **Non-Copyable Classes**
   - Restaurant: unic, nu poate fi copiat (business logic)
   - Table: obiect fizic, nu poate fi copiat
   - RestaurantLicense: licență unică, nu poate fi copiată

2. **Selective Function Control**
   - `= delete` pentru interzicerea explicită (C++11)
   - Private declaration pentru compatibilitate C++98
   - Inheritance-based approach pentru reutilizare

3. **Singleton Pattern Implementation**
   - RestaurantManager: doar o instanță pe aplicație
   - Copy operations complet interzise
   - Move operations interzise pentru siguranță

4. **Resource Management**
   - RestaurantEquipment: resurse scumpe, nu se copiază
   - Explicit control pentru avoid accidental copying
   - Move semantics pentru transfer eficient

### ✅ **Item 4 - Practici Bune (GOOD)**

1. **Member Initialization Lists**
   - Toate constructorii folosesc initialization lists
   - Inițializare directă, nu assignment

2. **Const Member Initialization**
   - Toți membrii const sunt inițializați în initialization list
   - Demonstrează imutabilitatea după construcție

3. **Static Member Definition**
   - Toți static membrii sunt definiți în fișierele .cpp
   - Inițializare corectă a contorilor globali

4. **Container Initialization**
   - Vector, map, și alte containere inițializate gol în initialization list
   - Populare în constructor body sau metode separate

5. **Smart Pointer Initialization**
   - shared_ptr și unique_ptr inițializați corect
   - Gestionare automată a memoriei

6. **Object Composition**
   - Obiecte complexe (DateTime în Reservation) inițializate prin copy constructor
   - Dependency injection prin smart pointers

### ✅ **Item 5 - Funcții Generate de Compilator**

1. **Compiler-Generated Functions**
   - Default constructor (când nu există alți constructori)
   - Copy constructor (shallow copy implicit)
   - Copy assignment operator (shallow assignment)
   - Destructor (cleanup automat pentru membri simpli)

2. **Move Semantics (C++11+)**
   - Move constructor (pentru optimizare)
   - Move assignment operator (pentru optimizare)

3. **Controlul Explicit**
   - `= default` pentru a forța generarea
   - `= delete` pentru a interzice generarea
   - Explicit declaration când ai nevoie de logică custom

4. **Rule of Three/Five**
   - Destructor, Copy constructor, Copy assignment (Rule of Three)
   - + Move constructor, Move assignment (Rule of Five)

### ❌ **Practici Greșite Demonstrate**

1. **Member Initialization Lists**
   - Toate constructorii folosesc initialization lists
   - Inițializare directă, nu assignment

2. **Const Member Initialization**
   - Toți membrii const sunt inițializați în initialization list
   - Demonstrează imutabilitatea după construcție

3. **Static Member Definition**
   - Toți static membrii sunt definiți în fișierele .cpp
   - Inițializare corectă a contorilor globali

4. **Container Initialization**
   - Vector, map, și alte containere inițializate gol în initialization list
   - Populare în constructor body sau metode separate

5. **Smart Pointer Initialization**
   - shared_ptr și unique_ptr inițializați corect
   - Gestionare automată a memoriei

6. **Object Composition**
   - Obiecte complexe (DateTime în Reservation) inițializate prin copy constructor
   - Dependency injection prin smart pointers

### ❌ **Item 4 - Practici Greșite** - Exemplele din `BadExamples.h`

1. **Membri Neinițializați**
   ```cpp
   class BadCustomer {
       int customer_id;     // ❌ Neinițializat - undefined behavior
       int loyalty_points;  // ❌ Neinițializat - undefined behavior
       bool is_vip;        // ❌ Neinițializat - undefined behavior
   };
   ```

2. **Ordinea Greșită de Inițializare**
   ```cpp
   class BadTable {
       std::string table_info;  // Se inițializează primul
       int table_number;        // Se inițializează al doilea
   public:
       BadTable(int num) 
           : table_number(num),                               // Al doilea
             table_info("Table " + std::to_string(table_number)) // Primul - EROARE!
       {}
   };
   ```

3. **Assignment în Loc de Initialization**
   ```cpp
   BadReservation(const std::string& name) {
       customer_name = name;  // ❌ Assignment după default construction
   }
   ```

4. **Static Members Nedefinite**
   ```cpp
   class BadRestaurant {
       static int count;  // ❌ Declarat dar niciodată definit
   };
   // Lipsește: int BadRestaurant::count = 0;
   ```

### ❌ **Item 5 - Probleme cu Funcțiile Generate**

1. **Shallow Copy Problems**
   ```cpp
   class BadResourceManager {
       char* data;  // Raw pointer - problema!
   public:
       // Compilatorul generează shallow copy - PERICULOS!
       // Două obiecte vor avea același pointer!
   };
   ```

2. **Assignment cu Const/Reference Members**
   ```cpp
   class BadAssignment {
       const int id_;
       std::string& name_ref_;
       // Compilatorul NU poate genera assignment operator!
   };
   ```

3. **Missing Rule of Three**
   ```cpp
   class IncompleteClass {
   public:
       ~IncompleteClass() { delete[] data; }  // Definit destructor
       // Dar lipsesc copy constructor și copy assignment!
       // = Double delete, memory leaks!
   private:
       char* data;
   };
   ```

## 🔧 Compilare și Rulare

### Opțiunea 1: CMake (Recomandată)
```bash
# Navighez în directorul proiectului
cd \\wsl.localhost\Ubuntu\home\cristianlatcu\tema2paoo

# Creez build directory
mkdir build
cd build

# Generez Makefile-uri
cmake ..

# Compilez
make

# Rulez aplicația
./restaurant_reservation_system
```

### Opțiunea 2: Makefile Direct
```bash
# Navighez în directorul proiectului
cd \\wsl.localhost\Ubuntu\home\cristianlatcu\tema2paoo

# Compilez versiunea release
make release

# Sau compilez versiunea debug
make debug

# Rulez aplicația
make run

# Sau rulez versiunea debug
make run-debug
```

### Opțiunea 3: Compilare Manuală
```bash
# Compilez toate fișierele
g++ -std=c++17 -Wall -Wextra -I include src/*.cpp -o restaurant_system

# Rulez aplicația
./restaurant_system
```

## 📋 Comenzi Makefile Disponibile

- `make all` sau `make release` - Compilează versiunea optimizată
- `make debug` - Compilează versiunea cu simboluri debug
- `make run` - Compilează și rulează versiunea release
- `make run-debug` - Compilează și rulează versiunea debug
- `make clean` - Șterge toate fișierele generate
- `make info` - Afișează informații despre build
- `make help` - Afișează ajutorul

## 🔍 Exemple de Cod

### Exemplu 1: Inițializare Corectă DateTime
```cpp
DateTime reservation_date(2025, 11, 20, 19, 30);
std::cout << "Reservation: " << reservation_date << std::endl;
// Output: 2025-11-20 19:30
```

### Exemplu 2: Creare Restaurant cu Inițializare Completă
```cpp
Restaurant restaurant("La Bella Vista", "123 Main St", "+1-555-FOOD", 11, 23);
restaurant.openForBusiness();
// Restaurant complet inițializat cu toate proprietățile
```

### Exemplu 3: Rezervare cu Dependințe
```cpp
auto customer = restaurant.addCustomer("John Doe", "+1-555-1234");
DateTime dinner_time(2025, 11, 20, 19, 0);
auto reservation = restaurant.makeReservation(customer, dinner_time, 4, 120, 
                                              "Anniversary dinner");
// Toate obiectele sunt inițializate corect înainte de utilizare
```

### Exemplu 4: Demonstrare Item 6 - Interzicerea Funcțiilor
```cpp
// Restaurant este non-copyable pentru că este o entitate unică
Restaurant restaurant("La Bella Vista", "123 Main St", "+1-555-FOOD");

// Acestea ar cauza EROARE de compilare:
// Restaurant copy = restaurant;          // ERROR: copy constructor deleted
// Restaurant another;
// another = restaurant;                  // ERROR: assignment operator deleted

// RestaurantLicense demonstrează diferite tehnici Item 6
RestaurantLicense license("ABC123", "Food Service License");
// RestaurantLicense copy_license = license;  // ERROR: explicitly deleted

// Singleton pattern - doar o instanță
auto& manager = RestaurantManager::getInstance();
// RestaurantManager copy_manager = manager;  // ERROR: cannot copy singleton
```

### Exemplu 5: Demonstrare Item 5 - Funcții Generate
```cpp
// Compilatorul generează automat aceste funcții pentru SimpleClass:
SimpleClass obj1;                    // Default constructor
SimpleClass obj2 = obj1;             // Copy constructor 
SimpleClass obj3; 
obj3 = obj1;                         // Copy assignment

// Pentru clase cu resurse, avem nevoie de Rule of Three:
ResourceOwner owner1("data.txt");    // Constructor
ResourceOwner owner2 = owner1;       // Copy constructor (custom)
ResourceOwner owner3;
owner3 = owner1;                     // Copy assignment (custom)
// Destructor (custom) - cleanup automat
```

## ⚠️ Probleme Comune

### 1. **Undefined Behavior din Membri Neinițializați**
```cpp
// GREȘIT
class BadExample {
    int value;  // Neinițializat
public:
    BadExample() {}  // Constructor gol
    int getValue() { return value; }  // Undefined behavior!
};

// CORECT
class GoodExample {
    int value;
public:
    GoodExample() : value(0) {}  // Inițializat explicit
    int getValue() { return value; }  // Sigur
};
```

### 2. **Linker Errors pentru Static Members**
```cpp
// În header
class Example {
    static int count;  // Doar declarație
};

// Trebuie în .cpp (OBLIGATORIU)
int Example::count = 0;  // Definire și inițializare
```

### 3. **Const Members Neinițializate**
```cpp
// GREȘIT - Nu va compila
class BadConst {
    const int id;
public:
    BadConst() { id = 123; }  // EROARE: nu poți asigna const
};

// CORECT
class GoodConst {
    const int id;
public:
    GoodConst(int value) : id(value) {}  // Inițializare în initialization list
};
```

## 🎓 Învățăminte Cheie

### Item 6 - Controlul Explicit al Funcțiilor Generate
1. **Folosește `= delete` pentru interzicere** - clar și explicit în C++11+
2. **Private + nedefinite pentru C++98** - mai veche dar funcțională
3. **Inheritance pentru reutilizare** - clasă de bază Uncopyable
4. **Gândește la semantica clasei** - restaurantul trebuie copiat? Masa fizică?
5. **Singleton needs special attention** - copy, assignment și move toate interzise
6. **Performance vs Safety** - uneori interzici pentru siguranță, nu performance

### Item 4 - Inițializarea Obiectelor
1. **Întotdeauna folosește member initialization lists** - mai eficient și necesar pentru const/reference members
2. **Inițializează TOȚI membrii** - în special primitive types care nu se auto-inițializează
3. **Respectă ordinea de declarare** - membrii se inițializează în ordinea din clasă, nu din initialization list
4. **Definește static members în .cpp** - declarația din header nu este suficientă
5. **Folosește const pentru imutabilitate** - dar doar dacă nu ai nevoie de assignment operator
6. **Testează cu debug builds** - undefined behavior poate fi detectat mai ușor

### Item 5 - Funcțiile Generate de Compilator
1. **Știu ce generează compilatorul** - default constructor, copy constructor, copy assignment, destructor
2. **Folosește Rule of Three/Five** - dacă definești unul, probabil ai nevoie de toate
3. **Controlează explicit generarea** - folosește `= default` și `= delete` în C++11+
4. **Atenție la shallow copy** - compilatorul nu știe de resurse custom (pointeri, file handles)
5. **Move semantics pentru performance** - în C++11+ pentru optimizare
6. **Testează copy și assignment** - asigură-te că funcționează corect cu obiectele tale

## 📞 Contact și Contribuții

Acest proiect demonstrează principiile fundamentale din Item 4 al cărții "Effective C++". Pentru întrebări sau îmbunătățiri, modificați codul și experimentați cu diferite scenarii de inițializare.

---
**Autor**: Demonstrație Item 4, Item 5 & Item 6 - Effective C++  
**Data**: November 2025  
**Versiune**: 3.0.0 (Item 4 + Item 5 + Item 6)