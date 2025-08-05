#ifndef ACTIVE_GUARD_SIMPLE_HPP
#define ACTIVE_GUARD_SIMPLE_HPP

#include <atomic>

/**
 * @brief Simple RAII class for managing atomic boolean flags
 * 
 * Usage:
 * void myFunction() {
 *     ActiveGuard guard(m_active);  // Sets m_active to true
 *     // ... your code here ...
 *     // m_active automatically set to false when guard goes out of scope
 * }
 */
class ActiveGuard {
public:
    explicit ActiveGuard(std::atomic_bool& flag) : m_flag(flag) {
        m_flag.store(true, std::memory_order_release);
    }
    
    ~ActiveGuard() {
        m_flag.store(false, std::memory_order_release);
    }
    
    // Delete copy operations
    ActiveGuard(const ActiveGuard&) = delete;
    ActiveGuard& operator=(const ActiveGuard&) = delete;
    
    // Allow move construction but not assignment (references can't be moved)
    ActiveGuard(ActiveGuard&&) = default;
    ActiveGuard& operator=(ActiveGuard&&) = delete;

private:
    std::atomic_bool& m_flag;
};

// Convenience macro
#define GUARD_ACTIVE(flag) ActiveGuard guard_##flag(flag)

#endif // ACTIVE_GUARD_SIMPLE_HPP