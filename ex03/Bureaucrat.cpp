#include "Bureaucrat.hpp"
#include "AForm.hpp"

// --- Forme Canonique ---

Bureaucrat::Bureaucrat() : _name("Default"), _grade(150) {
    // Grade par défaut le plus bas par sécurité
}

Bureaucrat::Bureaucrat(const std::string& name, int grade) : _name(name), _grade(grade) {
    // Vérification immédiate à la construction [cite: 131]
    if (grade < 1)
        throw GradeTooHighException();
    if (grade > 150)
        throw GradeTooLowException();
}

Bureaucrat::Bureaucrat(const Bureaucrat& other) : _name(other._name), _grade(other._grade) {
    // Constructeur de copie
}

Bureaucrat& Bureaucrat::operator=(const Bureaucrat& other) {
    if (this != &other) {
        // Attention: _name est const, on ne peut pas le réassigner !
        // On ne copie que ce qui peut changer : le grade.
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

// --- Fonctions Membres ---

void Bureaucrat::incrementGrade() {
    // Incrémenter le rang veut dire DIMINUER la valeur numérique (1 est le top) [cite: 139]
    if (_grade - 1 < 1)
        throw GradeTooHighException();
    _grade--;
}

void Bureaucrat::decrementGrade() {
    // Décrémenter le rang veut dire AUGMENTER la valeur numérique
    if (_grade + 1 > 150)
        throw GradeTooLowException();
    _grade++;
}

// --- Exceptions ---

// throw() à la fin est la spécification C++98 pour dire que cette fonction ne lance rien
const char* Bureaucrat::GradeTooHighException::what() const throw() {
    return "Grade is too high! Maximum is 1.";
}

const char* Bureaucrat::GradeTooLowException::what() const throw() {
    return "Grade is too low! Minimum is 150.";
}

// --- Surcharge << ---

std::ostream& operator<<(std::ostream& os, const Bureaucrat& b) {
    os << b.getName() << ", bureaucrat grade " << b.getGrade() << ".";
    return os;
}

void Bureaucrat::signForm(AForm& form) {
    try {
        form.beSigned(*this); // On essaie de signer
        // Si aucune exception n'est levée, on affiche le succès
        std::cout << _name << " signed " << form.getName() << std::endl;
    }
    catch ( const std::exception& e) {
        // Si beSigned lance une exception, on l'attrape ici pour afficher la raison
        std::cout << _name << " couldn't sign " << form.getName()
                  << " because " << e.what() << std::endl;
    }
}

void Bureaucrat::executeForm(AForm const & form) const {
    try {
        form.execute(*this);
        std::cout << _name << " executed " << form.getName() << std::endl;
    }
    catch (const std::exception& e) {
        std::cout << _name << " couldn't execute " << form.getName()
                  << " because " << e.what() << std::endl;
    }
}
