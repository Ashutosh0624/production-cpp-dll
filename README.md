# production-cpp-dll
Production-ready C++ doubly linked list library with comprehensive error handling, memory safety, and Debian packaging
# Production C++ Doubly Linked List Library

A professional-grade C++ doubly linked list implementation designed for production environments with comprehensive error handling, memory safety, and proper packaging.

## Features

### Core Functionality
- **Complete doubly linked list operations**: Insert, delete, traverse at any position
- **Exception-safe memory management**: RAII principles with proper cleanup
- **Deep copy semantics**: Copy constructor and assignment operator implemented
- **Move semantics support**: Efficient resource transfer for C++11+

### Production-Ready Qualities
- **Comprehensive error handling**: Enum-based return codes for all operations
- **Memory leak prevention**: Proper destructor implementation with cleanup verification
- **Exception safety**: Try-catch blocks around all memory allocations
- **Defensive programming**: Input validation and edge case handling
- **Professional documentation**: Doxygen-format comments throughout

### Build & Packaging
- **CMake build system**: Cross-platform compilation support
- **Debian packaging**: Ready-to-install .deb packages
- **Both shared and static libraries**: Flexible deployment options
- **Package manager integration**: Proper CMake config files for find_package()

## Quick Start

### Installation from .deb Package
```bash
# Download and install
sudo dpkg -i libdll1_1.0.0-1_amd64.deb libdll-dev_1.0.0-1_amd64.deb

# Use in your project
#include <dll/dll.h>
#include <dll/utility_methods.h>
```

### Build from Source
```bash
git clone https://github.com/yourusername/production-cpp-dll.git
cd production-cpp-dll
mkdir build && cd build
cmake ..
make
sudo make install
```

## Usage Example

```cpp
#include <dll/dll.h>
#include <iostream>

int main() {
    dll my_list;
    
    // Add elements
    if (my_list.set_head(10) == ll_utility::SUCCESS) {
        my_list.set_tail(20);
        my_list.set_nth_node(1, 15);
    }
    
    // Display list
    my_list.print_list();  // Output: 10 -> 15 -> 20
    
    // Safe copying
    dll copied_list = my_list;  // Deep copy, no memory issues
    
    return 0;
}
```

## API Reference

### Core Operations
- `ll_utility set_head(const int val)` - Insert at beginning
- `ll_utility set_tail(const int val)` - Insert at end  
- `ll_utility set_nth_node(const int pos, const int val)` - Insert at position
- `ll_utility delete_head()` - Remove first node
- `ll_utility delete_tail()` - Remove last node
- `ll_utility delete_nth_node(const int pos)` - Remove at position
- `ll_utility print_list() const` - Display all elements
- `ll_utility node_count(size_t* len)` - Get list size

### Error Codes
```cpp
enum class ll_utility {
    SUCCESS = 0,
    EMPTY_LIST = 1,
    HEAD_NULLPTR = -1,
    DANGLING_POINTER = -2,
    INVALID_INPUT = -3,
    MEMORY_ALLOCATION_FAILED = -4,
    NODE_NOT_FOUND = -5
};
```

## Technical Specifications

### Memory Management
- **Rule of Three compliance**: Destructor, copy constructor, assignment operator
- **Exception safety**: Strong guarantee for all operations
- **RAII principles**: Automatic resource management
- **Memory leak testing**: Valgrind clean execution

### Build Requirements
- **C++ Standard**: C++17 or later
- **CMake**: Version 3.16+
- **Compiler**: GCC 9+ or Clang 10+
- **Platform**: Linux (tested), Windows/macOS (compatible)

### Package Contents
- **libdll1**: Runtime shared library
- **libdll-dev**: Headers and development files
- **CMake integration**: Find_package() support

## Development

### Code Quality Standards
- Professional Doxygen documentation
- Comprehensive error handling
- Input validation on all public methods
- Exception safety guarantees
- const-correctness throughout

### Testing
```bash
# Run basic functionality test
cd build
make test

# Memory leak testing
valgrind --leak-check=full ./test_program
```

## License

MIT License - see LICENSE file for details

## Author

**Ashutosh Tiwari**
- Focus: Production-ready C++ libraries
- Specialization: Memory-safe data structures

## Contributing

1. Fork the repository
2. Create a feature branch
3. Ensure all tests pass
4. Submit pull request with detailed description

---

*This library demonstrates professional C++ development practices including proper memory management, exception safety, and production packaging.*
