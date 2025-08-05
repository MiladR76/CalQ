#pragma once

#include <atomic>

/**
 * @brief RAII guard for managing an atomic boolean flag
 * 
 * This class follows the RAII (Resource Acquisition Is Initialization) pattern
 * to automatically manage the state of an atomic boolean. The flag is set to
 * true upon construction and reset to false upon destruction, ensuring proper
 * cleanup even in the presence of exceptions.
 */
class AtomicFlagGuard {
public:
    /**
     * @brief Construct a new Atomic Flag Guard object
     * 
     * @param flag Reference to the atomic boolean to manage
     * @param set_value The value to set when entering scope (default: true)
     */
    explicit AtomicFlagGuard(std::atomic_bool& flag, bool set_value = true) 
        : m_flag(flag), m_original_value(flag.load()), m_reset_value(!set_value) {
        m_flag.store(set_value, std::memory_order_release);
    }

    /**
     * @brief Destroy the Atomic Flag Guard object
     * 
     * Automatically resets the flag to false (or the opposite of set_value)
     */
    ~AtomicFlagGuard() {
        m_flag.store(m_reset_value, std::memory_order_release);
    }

    // Delete copy constructor and copy assignment operator
    AtomicFlagGuard(const AtomicFlagGuard&) = delete;
    AtomicFlagGuard& operator=(const AtomicFlagGuard&) = delete;

    // Delete move constructor and move assignment operator
    AtomicFlagGuard(AtomicFlagGuard&&) = delete;
    AtomicFlagGuard& operator=(AtomicFlagGuard&&) = delete;

    /**
     * @brief Check if the flag is currently active
     * 
     * @return true if the flag is set to the active value
     */
    bool is_active() const {
        return m_flag.load(std::memory_order_acquire);
    }

    /**
     * @brief Get the original value of the flag before this guard was created
     * 
     * @return The original value of the atomic flag
     */
    bool original_value() const {
        return m_original_value;
    }

private:
    std::atomic_bool& m_flag;          ///< Reference to the managed atomic flag
    const bool m_original_value;       ///< Original value of the flag
    const bool m_reset_value;          ///< Value to reset to on destruction
};

/**
 * @brief Convenience macro for creating an atomic flag guard
 * 
 * Usage: ATOMIC_FLAG_GUARD(my_atomic_bool);
 */
#define ATOMIC_FLAG_GUARD(flag) AtomicFlagGuard guard_##flag(flag)