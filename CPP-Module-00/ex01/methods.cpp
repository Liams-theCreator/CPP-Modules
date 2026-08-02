#include "phonebook.hpp"
#include "contact.hpp"

static bool ask_field(const std::string &prompt, Contact &contact, bool (Contact::*setter)(std::string))
{
    std::string input;

    while (1)
    {
        std::cout << prompt;
        if (!std::getline(std::cin, input))
            return false;
        if ((contact.*setter)(input))
            return true;
        std::cout << "Field cannot be empty !" << '\n';
    }
}

void Phonebook::add_in()
{
    if (idx == 8)
        idx = 0;
    if (!ask_field("Enter First Name: ", contacts[idx], &Contact::set_FirstName)
        || !ask_field("Enter Last Name: ", contacts[idx], &Contact::set_LastName)
        || !ask_field("Enter Nickname: ", contacts[idx], &Contact::set_NickName)
        || !ask_field("Enter Phone Number: ", contacts[idx], &Contact::set_PhoneNumber)
        || !ask_field("Enter Darkest Secret: ", contacts[idx], &Contact::set_DarkestSecret))
        return;
    idx++;
    if (counter < 8)
        counter++;
}

std::string wide(std::string str)
{
    if (str.length() > 10)
        return str.substr(0, 9) + ".";
    return str;
}

void Phonebook::search_in()
{
    int i = 0;
    std::string input;

    std::cout << "|  Index   |First Name|Last Name | Nickname |" << '\n';
    while (i < counter)
    {
        std::cout << "|" << std::setw(10) << i;
        std::cout << "|" << std::setw(10) << wide(contacts[i].get_FirstName());
        std::cout << "|" << std::setw(10) << wide(contacts[i].get_LastName());
        std::cout << "|" << std::setw(10) << wide(contacts[i].get_NickName());
        std::cout << "|" << '\n' ;
        i++;
    }
    std::cout << "Enter Index: ";
    std::getline(std::cin, input);
    if (input.length() == 1 && input[0] >= '0' && input[0] <= '7')
    {
        int idx = input[0] - '0';
        if (idx < counter)
        {
            std::cout << "First Name : " << contacts[idx].get_FirstName() << '\n';
            std::cout << "Last Name  : " << contacts[idx].get_LastName() << '\n';
            std::cout << "Nickname   : " << contacts[idx].get_NickName() << '\n';
            std::cout << "Phone      : " << contacts[idx].get_PhoneNumber() << '\n';
            std::cout << "Secret     : " << contacts[idx].get_DarkestSecret() << '\n';
            return;
        }
    }
    std::cout << "Enter a valid index !" << '\n';
}