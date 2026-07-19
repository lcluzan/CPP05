#include "Bureaucrat.hpp"
#include "ShrubberyCreationForm.hpp"
#include "RobotomyRequestForm.hpp"
#include "PresidentialPardonForm.hpp"
#include <ctime>
#include <cstdlib>

int main() {
    // Seed for random numbers in Robotomy
    srand(time(NULL));

    Bureaucrat boss("The Boss", 1);
    Bureaucrat intern("Intern", 140); // High enough to sign shrubbery, but not to execute

    ShrubberyCreationForm tree("Home");
    RobotomyRequestForm robot("Bender");
    PresidentialPardonForm pardon("Fry");

    std::cout << "\n--- Testing Shrubbery ---" << std::endl;
    intern.signForm(tree);
    intern.executeForm(tree); // Should fail to execute (needs 137, has 140)
    boss.executeForm(tree);   // Should succeed

    std::cout << "\n--- Testing Robotomy ---" << std::endl;
    boss.signForm(robot);
    boss.executeForm(robot);  // Might fail or succeed (50% chance)
    boss.executeForm(robot);  // Try again to see the random effect

    std::cout << "\n--- Testing Pardon ---" << std::endl;
    boss.signForm(pardon);
    boss.executeForm(pardon); // Should succeed

    return 0;
}
