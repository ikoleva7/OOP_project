#include "Administrator.h"
#include <iostream>

Administrator::Administrator(const std::string& name, const std::string& password) :
    User(name, password, Role::Administrator)
{
}

Administrator& Administrator::getInstance()
{
    static Administrator instance;
    return instance;
}

std::shared_ptr<Project> Administrator::createProject(const std::string& name, const std::string& description)
{
    return std::make_shared<Project>(name, description);
}

void Administrator::archiveProject(std::shared_ptr<Project> project)
{
    if (project) project->setState(ProjectState::Archived);
}

void Administrator::addUserToProject(std::shared_ptr<User> user, std::shared_ptr<Project> project)
{
    if (user && project) project->addMember(user);
}

void Administrator::removeUserFromProject(std::shared_ptr<User> user, std::shared_ptr<Project> project)
{
    if (user && project) project->removeMember(user);
}

void Administrator::printHelp() const
{
    User::printHelp();
    std::cout << "  list-projects" << std::endl;
    std::cout << "  list-tasks" << std::endl;
    std::cout << "  register <username> <password> <role>" << std::endl;
    std::cout << "  create-project <name>" << std::endl;
    std::cout << "  archive-project <name>" << std::endl;
    std::cout << "  add-user-to-project <user> <project>" << std::endl;
    std::cout << "  remove-user <user>" << std::endl;
    std::cout << "  save" << std::endl;
    std::cout << "  load" << std::endl;
}

void Administrator::save(std::ofstream& out) const
{
    out << "Administrator\n";
    User::save(out);
}
