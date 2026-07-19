#include "Bureaucrat.hpp"

int main() {
    // Test 1: Valid creation and incrementation
    try {
        Bureaucrat bob("Bob", 2);
        std::cout << bob << std::endl;

        bob.incrementGrade(); // Upgrades to 1
        std::cout << "After increment: " << bob << std::endl;

        bob.incrementGrade(); // Should crash (throw exception) because 1 is the max
        std::cout << "This line should not print" << std::endl;
    }
    catch ( const std::exception& e) {
        std::cerr << "Exception caught: " << e.what() << std::endl;
    }

    std::cout << "-----------------------------------" << std::endl;

// Test 2: Invalid creation (grade too low)
    try {
        Bureaucrat jim("Jim", 151); // Should throw immediately
    }
    catch ( const std::exception& e) {
        std::cerr << "Exception caught for Jim: " << e.what() << std::endl;
    }

    std::cout << "-----------------------------------" << std::endl;

   // Test 3: Decrementation at limits
    try {
        Bureaucrat mike("Mike", 150);
        std::cout << mike << std::endl;

        mike.decrementGrade(); // Should throw because 150 is the min
    }
    catch ( const std::exception& e) {
        std::cerr << "Exception caught for Mike: " << e.what() << std::endl;
    }

    return 0;
}
