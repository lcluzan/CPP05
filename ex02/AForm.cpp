#include "AForm.hpp"
#include "Bureaucrat.hpp"

// --- Forme Canonique ---

AForm::AForm() : _name("Default Form"), _isSigned(false), _gradeToSign(150), _gradeToExecute(150) {}

AForm::AForm(const std::string& name, int gradeToSign, int gradeToExecute)
    : _name(name), _isSigned(false), _gradeToSign(gradeToSign), _gradeToExecute(gradeToExecute)
{
    // Vérification des bornes à la construction
    if (gradeToSign < 1 || gradeToExecute < 1)
        throw GradeTooHighException();
    if (gradeToSign > 150 || gradeToExecute > 150)
        throw GradeTooLowException();
}

AForm::AForm(const AForm& other)
    : _name(other._name), _isSigned(other._isSigned), _gradeToSign(other._gradeToSign), _gradeToExecute(other._gradeToExecute)
{
}

AForm& AForm::operator=(const AForm& other) {
    if (this != &other) {
        // On ne peut copier QUE l'état signé/non signé car les autres sont const
        this->_isSigned = other._isSigned;
    }
    return *this;
}

AForm::~AForm() {}

// --- Getters ---

const std::string& AForm::getName() const { return _name; }
bool AForm::getIsSigned() const { return _isSigned; }
int AForm::getGradeToSign() const { return _gradeToSign; }
int AForm::getGradeToExecute() const { return _gradeToExecute; }

// --- Actions ---

void AForm::beSigned(const Bureaucrat& bureaucrat) {
    // Si le grade du bureaucrate est plus grand (donc moins bon) que requis
    if (bureaucrat.getGrade() > _gradeToSign)
        throw GradeTooLowException();
    _isSigned = true;
}

// --- Exceptions ---

const char* AForm::GradeTooHighException::what() const throw() {
    return "Grade is too high!";
}

const char* AForm::GradeTooLowException::what() const throw() {
    return "Grade is too low!";
}

// --- Surcharge << ---

std::ostream& operator<<(std::ostream& os, const AForm& f) {
    os << "Form: " << f.getName()
       << " | Signed: " << (f.getIsSigned() ? "Yes" : "No")
       << " | Grade to sign: " << f.getGradeToSign()
       << " | Grade to exec: " << f.getGradeToExecute();
    return os;
}

void AForm::execute(Bureaucrat const & executor) const {
    if (!getIsSigned())
        throw AForm::NotSignedException();

    if (executor.getGrade() > getGradeToExecute())
        throw AForm::GradeTooLowException();

    // If checks pass, execute the specific action of the child class
    this->executeAction();
}

const char* AForm::NotSignedException::what() const throw() {
    return "Form is not signed!";
}
