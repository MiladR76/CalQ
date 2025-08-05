# ActiveGuard - RAII Atomic Boolean Management

This project provides a modern C++ RAII solution for automatically managing `std::atomic_bool` flags. The `ActiveGuard` class automatically sets the flag to `true` when constructed and `false` when destroyed, ensuring proper cleanup even in the presence of exceptions.

## Features

- **RAII-based**: Automatic resource management using C++ destructors
- **Thread-safe**: Uses `std::atomic_bool` for thread-safe operations
- **Exception-safe**: Guarantees cleanup even when exceptions are thrown
- **Modern C++**: Uses C++17 features and best practices
- **Multiple usage patterns**: Provides macros and explicit class usage

## Usage

### Method 1: Using the Macro (Recommended for simple cases)

```cpp
class MyClass {
private:
    std::atomic_bool m_active = false;

public:
    void myFunction() {
        GUARD_ACTIVE(m_active);  // Sets m_active to true
        
        // Your function logic here
        // m_active will be automatically set to false when function exits
    }
};
```

### Method 2: Named Guard (Useful for multiple guards)

```cpp
void myFunction() {
    GUARD_ACTIVE_NAMED(guard, m_active);  // Creates a guard named 'guard'
    
    // Your function logic here
}
```

### Method 3: Explicit Guard Creation (Most flexible)

```cpp
void myFunction() {
    ActiveGuard guard(m_active);  // Explicit creation
    
    // Your function logic here
}
```

## Key Benefits

1. **Automatic Cleanup**: No need to manually set the flag to `false` - it happens automatically
2. **Exception Safety**: Even if an exception is thrown, the flag will be properly reset
3. **Thread Safety**: Uses atomic operations for thread-safe flag management
4. **Memory Order**: Uses `std::memory_order_release` for optimal performance
5. **Move Semantics**: Supports move construction and assignment
6. **Copy Prevention**: Prevents accidental copying which could cause double cleanup

## Compilation

```bash
mkdir build
cd build
cmake ..
make
./active_guard_example
```

## Example Output

```
=== Testing ActiveGuard RAII functionality ===

Initial state: 0

Function started, m_active is: 1
Function ending, m_active is: 1
After someFunction: 0

Another function started, m_active is: 1
Another function ending, m_active is: 1
After anotherFunction: 0

Explicit guard function started, m_active is: 1
Explicit guard function ending, m_active is: 1
After explicitGuardFunction: 0

Before nested scope, m_active is: 0
Inside nested scope, m_active is: 1
After nested scope, m_active is: 0

After nestedScopeExample: 0
```

## Thread Safety

The implementation uses `std::atomic_bool` and atomic operations with `std::memory_order_release`, making it safe for use in multi-threaded environments.

## Exception Safety

The RAII pattern ensures that the flag is always reset to `false`, even if an exception is thrown during function execution. This prevents resource leaks and inconsistent state.

## Performance

- Minimal overhead: Only atomic operations
- No dynamic memory allocation
- Inline-friendly for modern compilers
- Uses appropriate memory ordering for performance
