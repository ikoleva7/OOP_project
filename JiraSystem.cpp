#include "JiraSystem.h"
#include "Administrator.h"
#include "Command.h"
#include "Lecturer.h"
#include "Student.h"
#include "TeachingAssistant.h"
#include <algorithm>
#include <fstream>
#include <iostream>
#include <sstream>

namespace {
std::string roleToString(Role role)
{
    if (role == Role::Student) return "Student";
    if (role == Role::TeachingAssistant) return "TeachingAssistant";
    if (role == Role::Lecturer) return "Lecturer";
    return "Administrator";
}

std::string priorityToString(TaskPriority priority)
{
    if (priority == TaskPriority::Low) return "Low";
    if (priority == TaskPriority::Medium) return "Medium";
    if (priority == TaskPriority::High) return "High";
    return "Critical";
}

std::string stateToString(TaskState state)
{
    if (state == TaskState::ToDo) return "ToDo";
    if (state == TaskState::InProgress) return "InProgress";
    if (state == TaskState::InReview) return "InReview";
    return "Done";
}
}

std::vector<std::string> JiraSystem::parseInput(const std::string& input) const
{
    std::vector<std::string> args;
    std::istringstream stream(input);
    std::string word;

    while (stream >> word) {
        args.push_back(word);
    }
    return args;
}

std::vector<std::shared_ptr<Project>> JiraSystem::getProjectsForUser(std::shared_ptr<User> user) const
{
    std::vector<std::shared_ptr<Project>> result;
    if (!user) return result;

    if (user->getRole() == Role::Administrator || user->getRole() == Role::Lecturer) {
        return projects;
    }

    for (const auto& project : projects) {
        if (isUserInProject(user, project)) {
            result.push_back(project);
        }
    }
    return result;
}

JiraSystem::JiraSystem() : isRunning(true), currentUser(nullptr)
{
    users.push_back(std::make_shared<Administrator>("admin", "admin"));
}

void JiraSystem::run()
{
    std::cout << "-FMI JIRA-" << std::endl;

    std::string inputLine;
    while (isRunning) {
        std::getline(std::cin, inputLine);

        if (inputLine.empty()) continue;

        std::vector<std::string> args = parseInput(inputLine);
        Command command(args);
        command.execute(*this);
    }
}

void JiraSystem::login(const std::string& username, const std::string& password)
{
    if (currentUser) {
        std::cout << "You are already logged in as " << currentUser->getName() << ". Please logout first." << std::endl;
        return;
    }

    auto user = getUser(username);
    if (user && user->getPassword() == password) {
        currentUser = user;
        std::cout << "Successfully logged in. Role: " << roleToString(user->getRole()) << "." << std::endl;
    }
    else {
        std::cout << "Invalid username or password." << std::endl;
    }
}

void JiraSystem::logout()
{
    if (!currentUser) {
        std::cout << "No user is currently logged in." << std::endl;
        return;
    }

    std::cout << "Goodbye, " << currentUser->getName() << "." << std::endl;
    currentUser = nullptr;
}

void JiraSystem::close()
{
    std::cout << "System shutting down..." << std::endl;
    isRunning = false;
}

std::shared_ptr<User> JiraSystem::getCurrentUser() const
{
    return currentUser;
}

std::shared_ptr<User> JiraSystem::getUser(const std::string& username) const
{
    for (const auto& user : users) {
        if (user->getName() == username) {
            return user;
        }
    }
    return nullptr;
}

std::shared_ptr<Project> JiraSystem::getProject(const std::string& projectName) const
{
    for (const auto& project : projects) {
        if (project->getName() == projectName) {
            return project;
        }
    }
    return nullptr;
}

std::shared_ptr<Task> JiraSystem::getTask(const std::string& taskId) const
{
    for (const auto& project : projects) {
        auto task = project->getTaskById(taskId);
        if (task) {
            return task;
        }
    }
    return nullptr;
}

std::shared_ptr<Stage> JiraSystem::getStage(const std::string& stageName) const
{
    for (const auto& project : projects) {
        auto stage = project->getStageByName(stageName);
        if (stage) {
            return stage;
        }
    }
    return nullptr;
}

const std::vector<std::shared_ptr<Project>>& JiraSystem::getAllProjects() const
{
    return projects;
}

bool JiraSystem::isUserInProject(std::shared_ptr<User> user, std::shared_ptr<Project> project) const
{
    if (!user || !project) return false;

    for (const auto& member : project->getMembers()) {
        if (member && member->getName() == user->getName()) {
            return true;
        }
    }
    return false;
}

void JiraSystem::addUser(std::shared_ptr<User> user)
{
    if (!user) return;
    if (getUser(user->getName())) {
        std::cout << "User already exists." << std::endl;
        return;
    }
    users.push_back(user);
}

bool JiraSystem::removeUser(std::shared_ptr<User> user)
{
    if (!user) return false;
    if (user->getRole() == Role::Administrator) {
        std::cout << "Administrator cannot be removed." << std::endl;
        return false;
    }

    for (const auto& project : projects) {
        project->removeMember(user);
    }
    users.erase(std::remove(users.begin(), users.end(), user), users.end());
    return true;
}

void JiraSystem::addProject(std::shared_ptr<Project> project)
{
    if (!project) return;
    if (getProject(project->getName())) {
        std::cout << "Project already exists." << std::endl;
        return;
    }
    projects.push_back(project);
}

void JiraSystem::registerUser(const std::string& username, const std::string& password, const std::string& role)
{
    if (getUser(username)) {
        std::cout << "User already exists." << std::endl;
        return;
    }

    try {
        if (role == "Student") addUser(std::make_shared<Student>(username, password));
        else if (role == "TeachingAssistant") addUser(std::make_shared<TeachingAssistant>(username, password));
        else if (role == "Lecturer") addUser(std::make_shared<Lecturer>(username, password));
        else {
            std::cout << "Invalid role. Use Student, TeachingAssistant or Lecturer." << std::endl;
            return;
        }
        std::cout << "User '" << username << "' registered." << std::endl;
    }
    catch (const std::exception& error) {
        std::cout << error.what() << std::endl;
    }
}

void JiraSystem::createProject(const std::string& projectName)
{
    if (getProject(projectName)) {
        std::cout << "Project already exists." << std::endl;
        return;
    }

    auto project = std::make_shared<Project>(projectName, "");
    projects.push_back(project);
    std::cout << "Project '" << projectName << "' created successfully." << std::endl;
}

void JiraSystem::archiveProject(const std::string& projectName)
{
    auto project = getProject(projectName);
    if (!project) {
        std::cout << "Project not found." << std::endl;
        return;
    }
    project->setState(ProjectState::Archived);
    std::cout << "Project archived successfully." << std::endl;
}

std::shared_ptr<Stage> JiraSystem::createStageForCurrentUser(const std::string& stageName)
{
    auto user = getCurrentUser();
    auto userProjects = getProjectsForUser(user);
    if (userProjects.empty()) {
        std::cout << "No project found for current user." << std::endl;
        return nullptr;
    }

    auto stage = std::make_shared<Stage>(stageName);
    userProjects[0]->addStage(stage);
    return stage;
}

std::shared_ptr<Stage> JiraSystem::getActiveStageForCurrentUser() const
{
    auto userProjects = getProjectsForUser(currentUser);
    for (const auto& project : userProjects) {
        for (const auto& stage : project->getStages()) {
            if (stage->getState() == StageState::Active) {
                return stage;
            }
        }
    }
    return nullptr;
}

void JiraSystem::moveTaskToStage(std::shared_ptr<Task> task, std::shared_ptr<Stage> targetStage)
{
    if (!task || !targetStage) return;

    for (const auto& project : projects) {
        for (const auto& stage : project->getStages()) {
            if (stage != targetStage && stage->containsTask(task->getID())) {
                stage->removeTask(task->getID());
            }
        }
    }

    targetStage->addTask(task);
}

void JiraSystem::printCurrentUserProfile() const
{
    if (!currentUser) return;

    std::cout << "Username: " << currentUser->getName() << std::endl;
    std::cout << "ID: " << currentUser->getID() << std::endl;
    std::cout << "Role: " << roleToString(currentUser->getRole()) << std::endl;
}

void JiraSystem::printAllProjects() const
{
    if (projects.empty()) {
        std::cout << "No projects." << std::endl;
        return;
    }

    for (const auto& project : projects) {
        project->printProj();
    }
}

void JiraSystem::printAllTasks() const
{
    bool hasTasks = false;
    for (const auto& project : projects) {
        for (const auto& task : project->getTasks()) {
            std::cout << project->getName() << " | ";
            task->printTask();
            hasTasks = true;
        }
    }
    if (!hasTasks) std::cout << "No tasks." << std::endl;
}

void JiraSystem::printProjectsForCurrentUser() const
{
    auto userProjects = getProjectsForUser(currentUser);
    if (userProjects.empty()) {
        std::cout << "You don't have projects." << std::endl;
        return;
    }

    for (const auto& project : userProjects) {
        project->printProj();
    }
}

void JiraSystem::printTasksForCurrentUser() const
{
    if (currentUser->getRole() == Role::Lecturer || currentUser->getRole() == Role::Administrator) {
        printAllTasks();
        return;
    }

    bool hasTasks = false;
    for (const auto& project : getProjectsForUser(currentUser)) {
        for (const auto& task : project->getTasks()) {
            task->printTask();
            hasTasks = true;
        }
    }
    if (!hasTasks) std::cout << "No tasks." << std::endl;
}

void JiraSystem::printCurrentUserTasksReport() const
{
    int completedTasks = 0;
    int inProgressTasks = 0;

    for (const auto& project : projects) {
        for (const auto& task : project->getTasks()) {
            auto assignee = task->getAssignee();
            if (assignee && currentUser && assignee->getName() == currentUser->getName()) {
                if (task->getState() == TaskState::Done) completedTasks++;
                if (task->getState() == TaskState::InProgress) inProgressTasks++;
                task->printTask();
            }
        }
    }

    std::cout << "Completed tasks: " << completedTasks << std::endl;
    std::cout << "In progress: " << inProgressTasks << std::endl;
    std::cout << "Performance score: " << completedTasks * 10 << std::endl;
}

void JiraSystem::printUpcomingTasksForCurrentUser() const
{
    bool hasTasks = false;
    for (const auto& project : projects) {
        for (const auto& task : project->getTasks()) {
            auto assignee = task->getAssignee();
            if (assignee && currentUser && assignee->getName() == currentUser->getName() && !task->isOverdue()) {
                task->printTask();
                hasTasks = true;
            }
        }
    }
    if (!hasTasks) std::cout << "No upcoming tasks." << std::endl;
}

void JiraSystem::searchTasksForCurrentUser(const std::string& keyword) const
{
    bool found = false;
    for (const auto& project : getProjectsForUser(currentUser)) {
        for (const auto& task : project->getTasks()) {
            if (task->getTitle().find(keyword) != std::string::npos ||
                task->getDescription().find(keyword) != std::string::npos) {
                task->printTask();
                found = true;
            }
        }
    }
    if (!found) std::cout << "No tasks found." << std::endl;
}

void JiraSystem::filterTasksForCurrentUser(TaskPriority priority) const
{
    bool found = false;
    for (const auto& project : getProjectsForUser(currentUser)) {
        for (const auto& task : project->getTasks()) {
            if (task->getPriority() == priority) {
                task->printTask();
                found = true;
            }
        }
    }
    if (!found) std::cout << "No tasks with priority " << priorityToString(priority) << "." << std::endl;
}

void JiraSystem::printStudentReport(const std::string& username) const
{
    auto student = getUser(username);
    if (!student || student->getRole() != Role::Student) {
        std::cout << "Student not found." << std::endl;
        return;
    }

    int completedTasks = 0;
    int gradedTasks = 0;
    int gradeSum = 0;

    for (const auto& project : projects) {
        for (const auto& task : project->getTasks()) {
            auto assignee = task->getAssignee();
            if (assignee && assignee->getName() == username) {
                if (task->getState() == TaskState::Done) completedTasks++;
                if (task->getGrade() > 0) {
                    gradedTasks++;
                    gradeSum += task->getGrade();
                }
            }
        }
    }

    std::cout << "Completed tasks: " << completedTasks << std::endl;
    if (gradedTasks == 0) std::cout << "Average grade: N/A" << std::endl;
    else std::cout << "Average grade: " << (double)gradeSum / gradedTasks << std::endl;
    std::cout << "Performance score: " << completedTasks * 10 << std::endl;
}

void JiraSystem::saveToFile(const std::string& filename) const
{
    std::ofstream outFile(filename);
    if (!outFile.is_open()) {
        std::cout << "Could not open file for saving." << std::endl;
        return;
    }

    outFile << users.size() << "\n";
    for (const auto& user : users) {
        user->save(outFile);
    }

    outFile << projects.size() << "\n";
    for (const auto& project : projects) {
        project->save(outFile);
    }

    std::cout << "Data saved successfully." << std::endl;
}

void JiraSystem::loadFromFile(const std::string& filename)
{
    std::ifstream inFile(filename);
    if (!inFile.is_open()) {
        std::cout << "Could not open file for loading." << std::endl;
        return;
    }

    std::string loggedUsername;
    if (currentUser) {
        loggedUsername = currentUser->getName();
    }

    users.clear();
    projects.clear();
    currentUser = nullptr;

    std::string temp;
    std::getline(inFile, temp);
    size_t usersCount = std::stoull(temp);

    for (size_t i = 0; i < usersCount; i++) {
        std::string role;
        std::string username;
        std::string password;
        std::getline(inFile, role);
        std::getline(inFile, username);
        std::getline(inFile, password);

        if (role == "Student") users.push_back(std::make_shared<Student>(username, password));
        else if (role == "TeachingAssistant") users.push_back(std::make_shared<TeachingAssistant>(username, password));
        else if (role == "Lecturer") users.push_back(std::make_shared<Lecturer>(username, password));
        else if (role == "Administrator") users.push_back(std::make_shared<Administrator>(username, password));
    }

    if (!getUser("admin")) {
        users.push_back(std::make_shared<Administrator>("admin", "admin"));
    }

    std::getline(inFile, temp);
    size_t projectsCount = std::stoull(temp);

    for (size_t i = 0; i < projectsCount; i++) {
        auto project = std::make_shared<Project>("loaded", "");
        project->load(inFile, *this);
        projects.push_back(project);
    }

    if (!loggedUsername.empty()) {
        currentUser = getUser(loggedUsername);
    }

    std::cout << "Data loaded successfully." << std::endl;
}
