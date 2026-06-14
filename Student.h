#pragma once
#include "Project.h"
#include "Task.h"
#include "User.h"
#include <iostream>
#include <memory>
#include <stdexcept>
#include <vector>

class Student : public User {
    std::vector<std::weak_ptr<Project>> joinedProjects;

public:
    Student(const std::string& name, const std::string& password);

    void joinProject(std::shared_ptr<Project> project);
    void listProjects() const;
    void listAllTasks() const;
    void createTask(std::shared_ptr<Project> project, const std::string& title, const std::string& description,
        TaskType type, TaskPriority priority, TaskState state, size_t date, size_t month, size_t year);
    void takeTask(std::shared_ptr<Task> task);
    void changeState(std::shared_ptr<Task> task, TaskState state);
    void addCommentToTask(std::shared_ptr<Task> task, const std::string& content);
    void listPersonalTasks() const;
    void listUpcomingTasks() const;
    void searchTasks(const std::string& keyword) const;
    void filterTasksByPriority(TaskPriority priority) const;
    void printStudentInfo() const;
    void printHelp() const override;
    void save(std::ofstream& out) const override;
};
