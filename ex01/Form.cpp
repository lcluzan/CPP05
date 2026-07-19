#include "Form.hpp"
#include "Bureaucrat.hpp"

// --- Canonical Form ---

Form::Form() : _name("Default Form"), _isSigned(false), _gradeToSign(150), _gradeToExecute(150) {}

Form::Form(const std::string& name, int gradeToSign, int gradeToExecute)
    : _name(name), _isSigned(false), _gradeToSign(gradeToSign), _gradeToExecute(gradeToExecute)
{
    // Bounds check upon construction
    if (gradeToSign < 1 || gradeToExecute < 1)
        throw GradeTooHighException();
    if (gradeToSign > 150 || gradeToExecute > 150)
        throw GradeTooLowException();
}

Form::Form(const Form& other)
    : _name(other._name), _isSigned(other._isSigned), _gradeToSign(other._gradeToSign), _gradeToExecute(other._gradeToExecute)
{
}

Form& Form::operator=(const Form& other) {
    if (this != &other) {
        // We can ONLY copy the signed/unsigned state because the others are const
        this->_isSigned = other._isSigned;
    }
    return *this;
}

Form::~Form() {}

// --- Getters ---

const std::string& Form::getName() const { return _name; }
bool Form::getIsSigned() const { return _isSigned; }
int Form::getGradeToSign() const { return _gradeToSign; }
int Form::getGradeToExecute() const { return _gradeToExecute; }

// --- Actions ---

void Form::beSigned(const Bureaucrat& bureaucrat) {
    // If the bureaucrat's grade is higher (thus worse) than required
    if (bureaucrat.getGrade() > _gradeToSign)
        throw GradeTooLowException();
    _isSigned = true;
}

// --- Exceptions ---

const char* Form::GradeTooHighException::what() const throw() {
    return "Grade is too high!";
}

const char* Form::GradeTooLowException::what() const throw() {
    return "Grade is too low!";
}

// --- << Overload ---

std::ostream& operator<<(std::ostream& os, const Form& f) {
    os << "Form: " << f.getName()
       << " | Signed: " << (f.getIsSigned() ? "Yes" : "No")
       << " | Grade to sign: " << f.getGradeToSign()
       << " | Grade to exec: " << f.getGradeToExecute();
    return os;
}