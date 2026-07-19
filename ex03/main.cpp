#include "Bureaucrat.hpp"
#include "AForm.hpp"
#include "Intern.hpp"

int main() {
    Intern someRandomIntern;
    AForm* rrf;
    AForm* invalidForm;

    std::cout << "--- Valid Form Creation ---" << std::endl;
    // Creates a Robotomy Request Form targeted at "Bender"[cite: 1]
    rrf = someRandomIntern.makeForm("robotomy request", "Bender");

    if (rrf) {
        Bureaucrat fry("Fry", 1); // High level bureaucrat to sign and execute
        fry.signForm(*rrf);
        fry.executeForm(*rrf);

        // Remember to delete dynamically allocated memory to avoid leaks!
        delete rrf;
    }

    std::cout << "\n--- Invalid Form Creation ---" << std::endl;
    // Test a form that does not exist
    invalidForm = someRandomIntern.makeForm("time travel request", "Fry");

    if (invalidForm) {
        delete invalidForm;
    }

    return 0;
}
