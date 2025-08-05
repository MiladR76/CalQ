#include "active_guard.hpp"
#include <iostream>

class YourClass {
public:
    YourClass() : m_active(false) {}

    void yourFunction() {
        // This is the simplest way to use it - just add this line at the start of your function
        GUARD_ACTIVE(m_active);
        
        // Your function logic here
        std::cout << "Function is active: " << m_active.load() << std::endl;
        
        // Do your work here...
        
        // No need to manually set m_active = false - it happens automatically!
    }

    void anotherFunction() {
        // Alternative: explicit guard creation
        ActiveGuard guard(m_active);
        
        std::cout << "Another function is active: " << m_active.load() << std::endl;
        
        // Your work here...
        
        // Guard automatically cleans up when function exits
    }

    // Check if currently active
    bool isActive() const {
        return m_active.load();
    }

private:
    std::atomic_bool m_active = false;  // Your variable
};

int main() {
    YourClass obj;
    
    std::cout << "Before function: " << obj.isActive() << std::endl;
    
    obj.yourFunction();
    
    std::cout << "After function: " << obj.isActive() << std::endl;
    
    obj.anotherFunction();
    
    std::cout << "After another function: " << obj.isActive() << std::endl;
    
    return 0;
}