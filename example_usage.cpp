#include "active_guard.hpp"
#include <iostream>
#include <thread>
#include <chrono>

class MyClass {
public:
    MyClass() : m_active(false) {}

    void someFunction() {
        // Method 1: Using the macro (recommended for simple cases)
        GUARD_ACTIVE(m_active);
        
        std::cout << "Function started, m_active is: " << m_active.load() << std::endl;
        
        // Simulate some work
        std::this_thread::sleep_for(std::chrono::milliseconds(100));
        
        std::cout << "Function ending, m_active is: " << m_active.load() << std::endl;
        // m_active will be automatically set to false when guard goes out of scope
    }

    void anotherFunction() {
        // Method 2: Using named guard (useful when you need multiple guards)
        GUARD_ACTIVE_NAMED(guard, m_active);
        
        std::cout << "Another function started, m_active is: " << m_active.load() << std::endl;
        
        // Simulate some work
        std::this_thread::sleep_for(std::chrono::milliseconds(50));
        
        std::cout << "Another function ending, m_active is: " << m_active.load() << std::endl;
    }

    void explicitGuardFunction() {
        // Method 3: Explicit guard creation (most flexible)
        ActiveGuard guard(m_active);
        
        std::cout << "Explicit guard function started, m_active is: " << m_active.load() << std::endl;
        
        // Simulate some work
        std::this_thread::sleep_for(std::chrono::milliseconds(75));
        
        std::cout << "Explicit guard function ending, m_active is: " << m_active.load() << std::endl;
    }

    void nestedScopeExample() {
        std::cout << "Before nested scope, m_active is: " << m_active.load() << std::endl;
        
        {
            GUARD_ACTIVE(m_active);
            std::cout << "Inside nested scope, m_active is: " << m_active.load() << std::endl;
        }
        
        std::cout << "After nested scope, m_active is: " << m_active.load() << std::endl;
    }

    // Getter to check the current state
    bool isActive() const {
        return m_active.load();
    }

private:
    std::atomic_bool m_active;
};

int main() {
    MyClass obj;
    
    std::cout << "=== Testing ActiveGuard RAII functionality ===\n\n";
    
    std::cout << "Initial state: " << obj.isActive() << "\n\n";
    
    obj.someFunction();
    std::cout << "After someFunction: " << obj.isActive() << "\n\n";
    
    obj.anotherFunction();
    std::cout << "After anotherFunction: " << obj.isActive() << "\n\n";
    
    obj.explicitGuardFunction();
    std::cout << "After explicitGuardFunction: " << obj.isActive() << "\n\n";
    
    obj.nestedScopeExample();
    std::cout << "After nestedScopeExample: " << obj.isActive() << "\n\n";
    
    return 0;
}