#include "atomic_flag_guard.h"
#include <iostream>
#include <atomic>

// Example: Your existing class with the atomic boolean
class YourClass {
private:
    std::atomic_bool m_active = false;  // Your existing member variable

public:
    // Your functions where you want to manage the flag
    void critical_function() {
        // Simply create the guard at the beginning of the function
        AtomicFlagGuard guard(m_active);
        
        // Now m_active is automatically true
        std::cout << "Inside critical_function, active: " << m_active.load() << std::endl;
        
        // Do your work here...
        // The flag will automatically be set to false when the function exits
        // (whether normally, via return, or via exception)
    }
    
    void another_critical_function() {
        // Alternative: use the convenience macro
        ATOMIC_FLAG_GUARD(m_active);
        
        std::cout << "Inside another_critical_function, active: " << m_active.load() << std::endl;
        
        // Your code here...
    }
    
    // Check current state
    bool is_active() const {
        return m_active.load();
    }
};

int main() {
    YourClass obj;
    
    std::cout << "Before: " << obj.is_active() << std::endl;
    
    obj.critical_function();
    std::cout << "After critical_function: " << obj.is_active() << std::endl;
    
    obj.another_critical_function();
    std::cout << "After another_critical_function: " << obj.is_active() << std::endl;
    
    return 0;
}