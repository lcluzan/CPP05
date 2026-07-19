#ifndef BUREAUCRAT_HPP
# define BUREAUCRAT_HPP

# include <iostream>
# include <string>
# include <exception>
#include "AForm.hpp"

class AForm;

class Bureaucrat
{
    private:
        const std::string   _name;
        int                 _grade;

    public:
        // Constructeurs et Destructeur
        Bureaucrat();                               // Canonique
        Bureaucrat(const std::string& name, int grade);
        Bureaucrat(const Bureaucrat& other);        // Canonique
        Bureaucrat& operator=(const Bureaucrat& other); // Canonique
        ~Bureaucrat();                              // Canonique

        // Getters
        const std::string& getName() const;
        int getGrade() const;

        // Actions
        void incrementGrade(); // Grade 3 -> 2
        void decrementGrade(); // Grade 3 -> 4
        void signForm(AForm& form);
        void executeForm(AForm const & form) const;

        // Classes d'Exception (imbriquées)
        // Elles héritent de std::exception pour s'intégrer au mécanisme standard
        class GradeTooHighException : public std::exception {
            public:
                virtual const char* what() const throw();
        };

        class GradeTooLowException : public std::exception {
            public:
                virtual const char* what() const throw();
        };
};

// Surcharge de l'opérateur d'insertion (hors de la classe)
std::ostream& operator<<(std::ostream& os, const Bureaucrat& b);

#endif
