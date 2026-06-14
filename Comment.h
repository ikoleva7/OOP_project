#pragma once
#include "User.h"
#include <ctime>
#include <fstream>
#include <memory>
#include <stdexcept>
#include <string>

class JiraSystem;

class Comment {
    std::weak_ptr<User> author;
    std::string description;
    std::time_t date;

public:
    Comment();
    Comment(const std::shared_ptr<User>& author, const std::string& description);

    std::shared_ptr<User> getAuthor() const;
    const std::string& getDescription() const;
    std::time_t getDate() const;

    void setAuthor(std::shared_ptr<User> author);
    void setDescription(const std::string& descr);
    void save(std::ofstream& out) const;
    void load(std::ifstream& in, JiraSystem& system);
};
