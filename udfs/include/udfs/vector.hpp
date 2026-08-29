#include <iostream>
#include <stdexcept>
#include <expected>
#include <string>
#include <memory>

#ifndef __SUBLIB_1_H__
#define __SUBLIB_1_H__
class udfslib
{
public:
    void print();
};
#endif

void vector_playground();
void enum_playground();
void union_playground();
void complex_playground();

// Class vs struct: https://stackoverflow.com/questions/54585/when-should-you-use-a-class-vs-a-struct-in-c
// struct is public by default - a struct is simply a class with members public by default
// use class when need specific destructors
struct Vector1 {
    double* elem; // pointer to elements
    int sz; // number of elements
};

enum class MyError
{
    invalid_input,
    overflow
};

// Abstract class cannot be returned from function directly
// must be a pointer
template<typename T>
class Container {
    public:
        // PURE virtual function, 
        // =0 means MUST be overriden
        virtual T& operator[](int i) const = 0; 
        // PURE virtual - makes it ABSTRACT BASE CLASS
        // to override use OVERRIDE:  int size() const override
        virtual int size() const = 0; // const member function(cannot change Class), MUST be overriden
        // REGULAR Virtual - CAN be overriden doesn't have to be
        // Distructor MUST BE VIRTUAL
        virtual ~Container() {} // destructor (§5.2.2)
        // Without VIRTUAL can NOT be OVERRIDEN
        // but can be REDECLARED

        // virtual std::unique_ptr<Container> clone() const {
        //     return std::make_unique<Container>(*this);
        // }; 
};

// see also vector.cpp
// =, ->, (), [] operators must be defined inside, other can be outside
template<typename T>
class MyVector: public Container<T> { // here :public
    // makes public members of Container public in MyVector
    // and protected are protected, private not accessible from child
    // :protected  
public:
    using value_type = T;
    
    // https://stackoverflow.com/questions/2785612/c-what-does-the-colon-after-a-constructor-mean
    // Reason for initializing the const data member in the initializer list is because 
    // no memory is allocated separately for const data member, 
    // it is folded in the symbol table due to which we need to initialize it 
    // in the initializer list. 

    // Reference members must be initialized using the Initializer List
    // default: https://stackoverflow.com/questions/20828907/the-new-syntax-default-in-c11
    // MyVector(int s) :elem{new double[s]}, sz{s} { std::cout << "Default constructor called" << std::endl; } // construct a Vector
    // virtual methods https://stackoverflow.com/questions/2391679/why-do-we-need-virtual-functions-in-c
    explicit MyVector(int s); // int to vec conversion, explicit means MyVector v = 7 is an error, MyVector v1(7) is ok
    MyVector(std::initializer_list<double>); // initialise with {}

    MyVector(const MyVector& a); // copy constructor
    MyVector& operator=(const MyVector& a); // copy assignment

    //&& means rvalue reference
    // rvalue is a value you can't assign to (eg an int returned by a function call)
    // noone can assign to rvalue, so we can steal/move it
    // lvalue is something that can appear on the left side of assignment
    MyVector(MyVector&& a); //move constructor
    MyVector& operator=(MyVector&& a); //move assignment

    T& operator[](int i) const override {// this not allowed due to not allowed auto and const mix: auto operator[](int i) -> T& const override { 
        if (i<0 || i>size()) throw std::out_of_range{"Anatoly's Vector operator []"};
        return elem[i];
        } // element access: subscripting
    auto my_new(int s) -> std::expected<MyVector, MyError>;
    virtual int size() const override; // const means method is not going to change Data of the class
    // !Range based for loop!: Note member function's first implicit argument is this
    // auto begin() -> T* const {return &this[0];} <- doesn't work
    // auto end() -> T* const {return this[0] + this->size();}
    // 
    // virtual methods https://stackoverflow.com/questions/2391679/why-do-we-need-virtual-functions-in-c
    ~MyVector(){delete[] elem;}
    T* begin() const {
        return elem;
    };
    T* end() const {
        return elem + size() ;
    };
    template <typename Oper>
    auto for_each(Oper op) {
        for (auto&x: this) op(x);
    }
protected: // if you want to access from child, but NOT from outside
    T* elem; // pointer to the elements
    int sz; // the number of elements
    std::unique_ptr<std::string> dummy = nullptr;
};