#include <iostream>
#include <string>
#include <utility>
#include "init_list.hpp"

// ---------------------------------------------------------------------------
// CASE 1: a base class with NO default constructor
// ---------------------------------------------------------------------------
// If the derived constructor does not name the base explicitly, C++ silently
// tries to call Base() -- the default constructor. Engine has none, so the
// only way to build a Car is to pass the argument up through the init list.

class Engine {
    int hp;
public:
    // No Engine() exists: the compiler does not generate one once we declare
    // any constructor of our own.
    explicit Engine(int h) : hp{h} {
        std::cout << "  Engine(" << h << ") constructed\n";
    }
    int power() const { return hp; }
    virtual ~Engine() = default;
};

class Car : public Engine {
    std::string model;
public:
    Car(int horsepower, std::string m)
        : Engine{horsepower},       // base first, written like a call
          model{std::move(m)}       // then members
    {
        std::cout << "  Car body runs last\n";
    }

    // Note: Engine() constructor MUST exist, it's silently added to child constructor
    // This would NOT compile -- there is no Engine() to fall back on:
    //   Car(int horsepower, std::string m) : model{std::move(m)} { }
    //   error: no matching function for call to 'Engine::Engine()'

    void show() const {
        std::cout << "  " << model << " with " << power() << "hp\n";
    }
};

// ---------------------------------------------------------------------------
// CASE 2: a const member
// ---------------------------------------------------------------------------
// By the time the constructor BODY runs, every member is already constructed.
// The body can only re-assign, and a const member can never be assigned. So
// the initializer list is the only place it can ever get its value.

class Config {
    const int max_retries;      // const: init list only
    std::string name;
public:
    Config(int r, std::string n)
        : max_retries{r},
          name{std::move(n)}
    {
        // This would NOT compile -- assignment, not initialization:
        //   max_retries = r;
        //   error: assignment of read-only member 'Config::max_retries'
        std::cout << "  Config body runs last\n";
    }

    void show() const {
        std::cout << "  " << name << " retries=" << max_retries << "\n";
    }
};

// ---------------------------------------------------------------------------

void init_list_playground() {
    std::cout << "--- CASE 1: base with no default constructor ---\n";
    Car c{300, "Lada"};
    c.show();

    std::cout << "--- CASE 2: const member ---\n";
    Config cfg{3, "prod"};
    cfg.show();

    // Note on ordering: members are initialized in the order they are DECLARED
    // in the class, not the order written in the list. Bases always go first.
    // Writing them out of order triggers -Wreorder (part of -Wall).
}
