#include "User.h"

size_t User::IDs = 0;

User::User(const std::string& name, const std::string& password, Role role) : ID(IDs++), role(role)
{
    setName(name);
    setPassword(password);
}

void User::setName(const std::string& name)
{
    if (name.empty()) {
        throw std::invalid_argument("Name can't be empty.");
    }
    this->name = name;
}

void User::setPassword(const std::string& password)
{
    if (password.empty()) {
        throw std::invalid_argument("Password can't be empty.");
    }
    this->password = password;
}

const std::string& User::getName() const
{
    return name;
}

const std::string& User::getPassword() const
{
    return password;
}

size_t User::getID() const
{
    return ID;
}

Role User::getRole() const
{
    return role;
}

void User::printHelp() const
{
    std::cout << "FMI JIRA HELP" << std::endl;
    std::cout << "Available commands:" << std::endl;
    std::cout << "  login <username> <password>" << std::endl;
    std::cout << "  logout" << std::endl;
    std::cout << "  help" << std::endl;
    std::cout << "  view-profile" << std::endl;
    std::cout << "  close" << std::endl;
}

void User::save(std::ofstream& out) const
{
    out << name << "\n";
    out << password << "\n";
}
