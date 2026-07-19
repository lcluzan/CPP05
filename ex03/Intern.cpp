#include "Intern.hpp"

// --- Orthodox Canonical Form ---
Intern::Intern() {}

Intern::Intern(const Intern& other) {
    (void)other; // Intern has no attributes to copy
}

Intern& Intern::operator=(const Intern& other) {
    (void)other;
    return *this;
}

Intern::~Intern() {}

// --- Private Creation Helpers ---
AForm* Intern::makeShrubbery(const std::string& target) const {
    return new ShrubberyCreationForm(target);
}

AForm* Intern::makeRobotomy(const std::string& target) const {
    return new RobotomyRequestForm(target);
}

AForm* Intern::makePresidential(const std::string& target) const {
    return new PresidentialPardonForm(target);
}

// --- Main makeForm Function ---
AForm* Intern::makeForm(const std::string& formName, const std::string& target) const {
    // Array of valid form names
    std::string formNames[3] = {
        "shrubbery creation",
        "robotomy request",
        "presidential pardon"
    };

    // Array of pointers to the member functions that create the forms
    AForm* (Intern::*formCreators[3])(const std::string& target) const = {
        &Intern::makeShrubbery,
        &Intern::makeRobotomy,
        &Intern::makePresidential
    };

    // Loop through to find a match
    for (int i = 0; i < 3; i++) {
        if (formName == formNames[i]) {
            std::cout << "Intern creates " << formName << std::endl; // Required success message
            // Call the corresponding member function via pointer and return the created object
            return (this->*formCreators[i])(target);
        }
    }

    // If the loop finishes without returning, the form doesn't exist
    std::cout << "Error: Intern cannot create '" << formName << "' because it does not exist." << std::endl; // Explicit error message[cite: 1]
    return NULL;
}
