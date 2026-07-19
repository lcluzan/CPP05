#ifndef INTERN_HPP
# define INTERN_HPP

# include <iostream>
# include <string>
# include "AForm.hpp"
# include "ShrubberyCreationForm.hpp"
# include "RobotomyRequestForm.hpp"
# include "PresidentialPardonForm.hpp"

class Intern
{
    private:
        // Helper functions to instantiate the concrete forms
        AForm* makeShrubbery(const std::string& target) const;
        AForm* makeRobotomy(const std::string& target) const;
        AForm* makePresidential(const std::string& target) const;

    public:
        // Orthodox Canonical Form
        Intern();
        Intern(const Intern& other);
        Intern& operator=(const Intern& other);
        ~Intern();

        // The main required function returning a pointer to AForm
        AForm* makeForm(const std::string& formName, const std::string& target) const;
};

#endif
