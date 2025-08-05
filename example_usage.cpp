#include "atomic_flag_guard.h"
#include <iostream>
#include <thread>
#include <chrono>

class MyClass {
private:
    std::atomic_bool m_active = false;

public:
    // Method 1: Using the RAII guard directly
    void some_function() {
        // Create the guard - m_active becomes true automatically
        AtomicFlagGuard guard(m_active);
        
        std::cout << "Entered some_function, m_active = " << m_active.load() << std::endl;
        
        // Do some work...
        std::this_thread::sleep_for(std::chrono::milliseconds(100));
        
        // When this function exits (normally or via exception),
        // the guard's destructor will automatically set m_active to false
    }
    
    // Method 2: Using the convenience macro
    void another_function() {
        ATOMIC_FLAG_GUARD(m_active);  // Expands to: AtomicFlagGuard guard_m_active(m_active);
        
        std::cout << "Entered another_function, m_active = " << m_active.load() << std::endl;
        
        // Simulate some work that might throw an exception
        if (false) {  // Change to true to test exception safety
            throw std::runtime_error("Something went wrong!");
        }
        
        std::this_thread::sleep_for(std::chrono::milliseconds(100));
        
        // m_active will be automatically set to false when exiting
    }
    
    // Method 3: Using RAII with early return
    void function_with_early_return(bool should_return_early) {
        AtomicFlagGuard guard(m_active);
        
        std::cout << "Entered function_with_early_return, m_active = " << m_active.load() << std::endl;
        
        if (should_return_early) {
            std::cout << "Returning early, but m_active will still be reset!" << std::endl;
            return;  // Guard destructor will still be called
        }
        
        // Normal processing...
        std::this_thread::sleep_for(std::chrono::milliseconds(100));
    }
    
    // Method 4: Nested function calls (multiple guards)
    void outer_function() {
        AtomicFlagGuard outer_guard(m_active);
        std::cout << "In outer_function, m_active = " << m_active.load() << std::endl;
        
        inner_function();
        
        std::cout << "Back in outer_function, m_active = " << m_active.load() << std::endl;
    }
    
    void inner_function() {
        // This will temporarily change m_active, but it will be restored
        // when this guard is destroyed
        std::cout << "In inner_function, m_active = " << m_active.load() << std::endl;
        std::this_thread::sleep_for(std::chrono::milliseconds(50));
    }
    
    // Utility function to check the current state
    bool is_active() const {
        return m_active.load();
    }
    
    // Thread-safe function using the guard
    void thread_safe_function(int thread_id) {
        AtomicFlagGuard guard(m_active);
        
        std::cout << "Thread " << thread_id << " entered, m_active = " 
                  << m_active.load() << std::endl;
        
        // Simulate some work
        std::this_thread::sleep_for(std::chrono::milliseconds(200));
        
        std::cout << "Thread " << thread_id << " finishing, m_active = " 
                  << m_active.load() << std::endl;
    }
};

int main() {
    MyClass obj;
    
    std::cout << "=== Testing basic RAII functionality ===" << std::endl;
    std::cout << "Initial state: m_active = " << obj.is_active() << std::endl;
    
    obj.some_function();
    std::cout << "After some_function: m_active = " << obj.is_active() << std::endl;
    
    std::cout << "\n=== Testing with macro ===" << std::endl;
    obj.another_function();
    std::cout << "After another_function: m_active = " << obj.is_active() << std::endl;
    
    std::cout << "\n=== Testing early return ===" << std::endl;
    obj.function_with_early_return(true);
    std::cout << "After early return: m_active = " << obj.is_active() << std::endl;
    
    std::cout << "\n=== Testing nested calls ===" << std::endl;
    obj.outer_function();
    std::cout << "After nested calls: m_active = " << obj.is_active() << std::endl;
    
    std::cout << "\n=== Testing exception safety ===" << std::endl;
    try {
        // You can modify another_function to throw an exception to test this
        obj.another_function();
    } catch (const std::exception& e) {
        std::cout << "Caught exception: " << e.what() << std::endl;
    }
    std::cout << "After exception: m_active = " << obj.is_active() << std::endl;
    
    std::cout << "\n=== Testing multi-threading ===" << std::endl;
    std::thread t1(&MyClass::thread_safe_function, &obj, 1);
    std::thread t2(&MyClass::thread_safe_function, &obj, 2);
    
    t1.join();
    t2.join();
    
    std::cout << "Final state: m_active = " << obj.is_active() << std::endl;
    
    return 0;
}