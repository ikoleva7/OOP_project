#pragma once
#include "Project.h"
#include "Stage.h"
#include "Task.h"
#include "TaskPriority.h"
#include "User.h"
#include <memory>
#include <string>
#include <vector>

class JiraSystem {
private:
    bool isRunning;
    std::shared_ptr<User> currentUser;
    std::vector<std::shared_ptr<User>> users;
    std::vector<std::shared_ptr<Project>> projects;

    std::vector<std::string> parseInput(const std::string& input) const;
    std::vector<std::shared_ptr<Project>> getProjectsForUser(std::shared_ptr<User> user) const;

public:
    JiraSystem();
    ~JiraSystem() = default;

    void run();
    void login(const std::string& username, const std::string& password);
    void logout();
    void close();

    std::shared_ptr<User> getCurrentUser() const;
    std::shared_ptr<User> getUser(const std::string& username) const;
    std::shared_ptr<Project> getProject(const std::string& projectName) const;
    std::shared_ptr<Task> getTask(const std::string& taskId) const;
    std::shared_ptr<Stage> getStage(const std::string& stageName) const;
    const std::vector<std::shared_ptr<Project>>& getAllProjects() const;

    bool isUserInProject(std::shared_ptr<User> user, std::shared_ptr<Project> project) const;
    void addUser(std::shared_ptr<User> user);
    bool removeUser(std::shared_ptr<User> user);
    void addProject(std::shared_ptr<Project> project);
    void registerUser(const std::string& username, const std::string& password, const std::string& role);
    void createProject(const std::string& projectName);
    void archiveProject(const std::string& projectName);
    std::shared_ptr<Stage> createStageForCurrentUser(const std::string& stageName);
    std::shared_ptr<Stage> getActiveStageForCurrentUser() const;
    void moveTaskToStage(std::shared_ptr<Task> task, std::shared_ptr<Stage> targetStage);

    void printCurrentUserProfile() const;
    void printAllProjects() const;
    void printAllTasks() const;
    void printProjectsForCurrentUser() const;
    void printTasksForCurrentUser() const;
    void printCurrentUserTasksReport() const;
    void printUpcomingTasksForCurrentUser() const;
    void searchTasksForCurrentUser(const std::string& keyword) const;
    void filterTasksForCurrentUser(TaskPriority priority) const;
    void printStudentReport(const std::string& username) const;

    void saveToFile(const std::string& filename) const;
    void loadFromFile(const std::string& filename);
};
