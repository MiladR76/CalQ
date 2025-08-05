# AtomicFlagGuard - RAII for Atomic Boolean Management

A modern C++17 RAII (Resource Acquisition Is Initialization) class for automatically managing atomic boolean flags.

## Overview

The `AtomicFlagGuard` class automatically sets an atomic boolean to `true` when entering a function scope and resets it to `false` when leaving the scope. This ensures proper cleanup even in the presence of exceptions or early returns.

## Features

- **Exception Safe**: Guarantees flag reset even if exceptions are thrown
- **Thread Safe**: Uses proper memory ordering for atomic operations
- **Modern C++**: Follows C++17 best practices
- **Zero Overhead**: Minimal runtime cost
- **Easy Integration**: Drop-in solution for existing code

## Basic Usage

```cpp
#include "atomic_flag_guard.h"

class MyClass {
private:
    std::atomic_bool m_active = false;

public:
    void my_function() {
        // Method 1: Direct usage
        AtomicFlagGuard guard(m_active);
        
        // m_active is now true
        // Do your work here...
        
        // m_active automatically becomes false when function exits
    }
    
    void another_function() {
        // Method 2: Using convenience macro
        ATOMIC_FLAG_GUARD(m_active);
        
        // m_active is now true
        // Your code here...
        
        // Automatic cleanup on scope exit
    }
};
```

## Key Benefits

1. **Automatic Cleanup**: No need to manually reset the flag
2. **Exception Safety**: Flag is always reset, even if exceptions occur
3. **Early Return Safe**: Works correctly with multiple return points
4. **Thread Safe**: Proper atomic memory ordering
5. **Copy/Move Protected**: Prevents accidental copying or moving

## Memory Ordering

The class uses:
- `std::memory_order_release` for stores (ensuring visibility to other threads)
- `std::memory_order_acquire` for loads (ensuring we see the latest value)

## Thread Safety

While the guard itself is thread-safe for the atomic operations, note that:
- Multiple threads can each have their own guard instances
- The atomic flag can be safely accessed from multiple threads
- The "last writer wins" principle applies when multiple guards operate on the same flag

## Files

- `atomic_flag_guard.h` - The main RAII guard class
- `example_usage.cpp` - Comprehensive examples and test cases
- `simple_usage_example.cpp` - Basic integration example
- `Makefile` - Build configuration

## Building

```bash
# Basic build
make

# Run examples
make run

# Debug build
make debug

# Strict compilation with sanitizers
make strict

# Clean up
make clean
```

## Requirements

- C++17 or later
- Compiler with atomic support (GCC 7+, Clang 5+, MSVC 2017+)

## Integration

Simply include the header file in your project:

```cpp
#include "atomic_flag_guard.h"
```

No additional linking required - it's header-only!
