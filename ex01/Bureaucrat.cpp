#include "Bureaucrat.hpp"
#include "Form.hpp"

// --- Canonical Form ---

Bureaucrat::Bureaucrat() : _name("Default"), _grade(150) {
    // Lowest default grade for safety
}

Bureaucrat::Bureaucrat(const std::string& name, int grade) : _name(name), _grade(grade) {
    // Immediate check upon construction
    if (grade < 1)
        throw GradeTooHighException();
    if (grade > 150)
        throw GradeTooLowException();
}

Bureaucrat::Bureaucrat(const Bureaucrat& other) : _name(other._name), _grade(other._grade) {
    // Copy constructor
}

Bureaucrat& Bureaucrat::operator=(const Bureaucrat& other) {
    if (this != &other) {
        // Warning: _name is const, it cannot be reassigned!
        // We only copy what can change: the grade.
        this->_grade = other._grade;
    }
    return *this;
}

Bureaucrat::~Bureaucrat() {}

// --- Getters ---

const std::string& Bureaucrat::getName() const {
    return _name;
}

int Bureaucrat::getGrade() const {
    return _grade;
}

// --- Member Functions ---

void Bureaucrat::incrementGrade() {
    // Incrementing the rank means DECREASING the numerical value (1 is the top)
    if (_grade - 1 < 1)
        throw GradeTooHighException();
    _grade--;
}

void Bureaucrat::decrementGrade() {
    // Decrementing the rank means INCREASING the numerical value
    if (_grade + 1 > 150)
        throw GradeTooLowException();
    _grade++;
}

// --- Exceptions ---

// throw() at the end is the C++98 specification to state that this function throws nothing
const char* Bureaucrat::GradeTooHighException::what() const throw() {
    return "Grade is too high! Maximum is 1.";
}

const char* Bureaucrat::GradeTooLowException::what() const throw() {
    return "Grade is too low! Minimum is 150.";
}

// --- << Overload ---

std::ostream& operator<<(std::ostream& os, const Bureaucrat& b) {
    os << b.getName() << ", bureaucrat grade " << b.getGrade() << ".";
    return os;
}

void Bureaucrat::signForm(Form& form) {
    try {
        form.beSigned(*this); // We try to sign
        // If no exception is thrown, we display success
        std::cout << _name << " signed " << form.getName() << std::endl;
    }
    catch ( const std::exception& e) {
        // If beSigned throws an exception, we catch it here to display the reason
        std::cout << _name << " couldn't sign " << form.getName()
                  << " because " << e.what() << std::endl;
    }
}