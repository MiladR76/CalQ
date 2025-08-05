#ifndef ACTIVE_GUARD_HPP
#define ACTIVE_GUARD_HPP

#include <atomic>
#include <memory>

/**
 * @brief RAII class for automatically managing an atomic boolean flag
 * 
 * This class sets the target atomic_bool to true when constructed
 * and automatically sets it to false when destroyed (goes out of scope).
 * Perfect for tracking when a function or scope is active.
 */
class ActiveGuard {
public:
    /**
     * @brief Constructor - sets the target atomic_bool to true
     * @param active_flag Reference to the atomic_bool to manage
     */
    explicit ActiveGuard(std::atomic_bool& active_flag) 
        : m_active_flag(active_flag) {
        m_active_flag.store(true, std::memory_order_release);
    }

    /**
     * @brief Destructor - sets the target atomic_bool to false
     */
    ~ActiveGuard() {
        m_active_flag.store(false, std::memory_order_release);
    }

    // Delete copy constructor and assignment operator
    ActiveGuard(const ActiveGuard&) = delete;
    ActiveGuard& operator=(const ActiveGuard&) = delete;

    // Allow move constructor but delete move assignment (references can't be moved)
    ActiveGuard(ActiveGuard&&) = default;
    ActiveGuard& operator=(ActiveGuard&&) = delete;

private:
    std::atomic_bool& m_active_flag;
};

/**
 * @brief Macro for easier usage - creates a guard with automatic naming
 * @param flag The atomic_bool variable to guard
 */
#define GUARD_ACTIVE(flag) \
    ActiveGuard guard_##flag(flag)

/**
 * @brief Macro for creating a named guard
 * @param name The name for the guard variable
 * @param flag The atomic_bool variable to guard
 */
#define GUARD_ACTIVE_NAMED(name, flag) \
    ActiveGuard name(flag)

#endif // ACTIVE_GUARD_HPP