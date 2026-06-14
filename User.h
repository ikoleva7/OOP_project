#pragma once
#include "Roles.h"
#include <fstream>
#include <iostream>
#include <memory>
#include <stdexcept>
#include <string>

class User : public std::enable_shared_from_this<User> {
    static size_t IDs;
    size_t ID;
    std::string name;
    std::string password;
    Role role;

public:
    User(const std::string& name, const std::string& password, Role role);
    virtual ~User() = default;

    void setName(const std::string& name);
    void setPassword(const std::string& password);

    const std::string& getName() const;
    const std::string& getPassword() const;
    size_t getID() const;
    Role getRole() const;

    virtual void printHelp() const;
    virtual void save(std::ofstream& out) const;
};
