#include "phonebook.hpp"

bool Contact::set_field(std::string &field, std::string value)
{
    if (value.empty())
        return false;
    field = value;
    return true;
}

bool Contact::set_FirstName(std::string FirstName)
{
    return set_field(this->FirstName, FirstName);
}

std::string Contact::get_FirstName()
{
    return FirstName;
}

bool Contact::set_LastName(std::string LastName)
{
    return set_field(this->LastName, LastName);
}

std::string Contact::get_LastName()
{
    return LastName;
}

bool Contact::set_NickName(std::string NickName)
{
    return set_field(this->NickName, NickName);
}

std::string Contact::get_NickName()
{
    return NickName;
}

bool Contact::set_DarkestSecret(std::string DarkestSecret)
{
    return set_field(this->DarkestSecret, DarkestSecret);
}

std::string Contact::get_DarkestSecret()
{
    return DarkestSecret;
}

bool Contact::set_PhoneNumber(std::string PhoneNumber)
{
    return set_field(this->PhoneNumber, PhoneNumber);
}

std::string Contact::get_PhoneNumber()
{
    return PhoneNumber;
}