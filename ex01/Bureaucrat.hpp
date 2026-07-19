#ifndef BUREAUCRAT_HPP
# define BUREAUCRAT_HPP

# include <iostream>
# include <string>
# include <exception>

class Form;

class Bureaucrat
{
    private:
        const std::string   _name;
        int                 _grade;

    public:
        // Constructors and Destructor
        Bureaucrat();                               // Canonical
        Bureaucrat(const std::string& name, int grade);
        Bureaucrat(const Bureaucrat& other);        // Canonical
        Bureaucrat& operator=(const Bureaucrat& other); // Canonical
        ~Bureaucrat();                              // Canonical

        // Getters
        const std::string& getName() const;
        int getGrade() const;

        // Actions
        void incrementGrade(); // Grade 3 -> 2
        void decrementGrade(); // Grade 3 -> 4

        // New method
        void signForm(Form& form);

        // Exception Classes (nested)
        // They inherit from std::exception to integrate with the standard mechanism
        class GradeTooHighException : public std::exception {
            public:
                virtual const char* what() const throw();
        };

        class GradeTooLowException : public std::exception {
            public:
                virtual const char* what() const throw();
        };
};

// Insertion operator overload (outside the class)
std::ostream& operator<<(std::ostream& os, const Bureaucrat& b);

#endif