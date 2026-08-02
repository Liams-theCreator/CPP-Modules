#ifndef INTERN_HPP
#define INTERN_HPP

#include "AForm.hpp"
#include <exception>
#include <string>

class Intern
{
    public:
        class FormNotFoundException : public std::exception
        {
            public:
                const char* what() const throw();
        };

        Intern();
        Intern(const Intern &other);
        Intern &operator=(const Intern &other);
        ~Intern();

        AForm* makeForm(const std::string formName, const std::string target);
};

#endif