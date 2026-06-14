#pragma once
#include "Project.h"
#include "User.h"
#include <memory>
#include <string>

class Administrator : public User {
public:
    Administrator(const std::string& name = "admin", const std::string& password = "admin");

    static Administrator& getInstance();
    std::shared_ptr<Project> createProject(const std::string& name, const std::string& description = "");
    void archiveProject(std::shared_ptr<Project> project);
    void addUserToProject(std::shared_ptr<User> user, std::shared_ptr<Project> project);
    void removeUserFromProject(std::shared_ptr<User> user, std::shared_ptr<Project> project);
    void printHelp() const override;
    void save(std::ofstream& out) const override;
};
