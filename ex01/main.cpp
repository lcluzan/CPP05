#include "Bureaucrat.hpp"
#include "Form.hpp"

int main() {
    // 1. Test form creation
    try {
        Form invalid("Impossible", 0, 5); // Should crash
    }
    catch ( const std::exception& e) {
        std::cerr << "Error creating form: " << e.what() << std::endl;
    }

    std::cout << "-----------------------------------" << std::endl;

    // 2. Signature scenario
    Bureaucrat boss("The Boss", 1);
    Bureaucrat stagiaire("Stagiaire", 150);

    Form contract("Contract A38", 50, 50); // Grade 50 required to sign
    Form notice("Notice", 150, 150);       // Anyone can sign

    std::cout << contract << std::endl;
    std::cout << notice << std::endl;

    std::cout << "--- Stagiaire tries to sign ---" << std::endl;
    // The intern (150) tries to sign the contract (needs 50) -> Fail
    stagiaire.signForm(contract);
    // The intern tries to sign the notice (needs 150) -> Success
    stagiaire.signForm(notice);

    std::cout << "--- Boss tries to sign ---" << std::endl;
    // The boss (1) tries to sign the contract (needs 50) -> Success
    boss.signForm(contract);

    std::cout << "--- Final State ---" << std::endl;
    std::cout << contract << std::endl;
    std::cout << notice << std::endl;

    return 0;
}