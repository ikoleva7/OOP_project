#pragma once
#include "ProjectState.h"
#include "Stage.h"
#include "Task.h"
#include "User.h"
#include <fstream>
#include <memory>
#include <string>
#include <vector>

class JiraSystem;

class Project {
    std::string name;
    std::string description;
    std::vector<std::shared_ptr<User>> members;
    std::vector<std::shared_ptr<Task>> tasks;
    std::vector<std::shared_ptr<Stage>> stages;
    ProjectState state;

public:
    Project(const std::string& name, const std::string& description);

    const std::string& getName() const;
    const std::string& getDescription() const;
    ProjectState getState() const;

    void printProj() const;
    void addMember(std::shared_ptr<User> user);
    void addTask(std::shared_ptr<Task> task);
    void addStage(std::shared_ptr<Stage> stage);
    void printTasks() const;
    void setState(ProjectState newState);
    void removeMember(std::shared_ptr<User> user);

    const std::vector<std::shared_ptr<Stage>>& getStages() const;
    const std::vector<std::shared_ptr<User>>& getMembers() const;
    const std::vector<std::shared_ptr<Task>>& getTasks() const;
    std::shared_ptr<Task> getTaskById(const std::string& taskId) const;
    std::shared_ptr<Stage> getStageByName(const std::string& stageName) const;

    void save(std::ofstream& out) const;
    void load(std::ifstream& in, JiraSystem& system);
};
