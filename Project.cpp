#include "Project.h"
#include "JiraSystem.h"
#include <algorithm>
#include <iostream>

Project::Project(const std::string& name, const std::string& description) :
    name(name), description(description), state(ProjectState::Active)
{
}

const std::string& Project::getName() const
{
    return name;
}

const std::string& Project::getDescription() const
{
    return description;
}

ProjectState Project::getState() const
{
    return state;
}

void Project::printProj() const
{
    std::string stateText = "Active";
    if (state == ProjectState::Finished) stateText = "Finished";
    else if (state == ProjectState::Archived) stateText = "Archived";

    std::cout << "- " << name;
    if (!description.empty()) {
        std::cout << " | " << description;
    }
    std::cout << " | " << stateText << std::endl;
}

void Project::addMember(std::shared_ptr<User> user)
{
    if (!user) return;

    for (const auto& member : members) {
        if (member && member->getName() == user->getName()) {
            return;
        }
    }
    members.push_back(user);
}

void Project::addTask(std::shared_ptr<Task> task)
{
    if (task) {
        tasks.push_back(task);
    }
}

void Project::addStage(std::shared_ptr<Stage> stage)
{
    if (!stage) return;

    for (const auto& currentStage : stages) {
        if (currentStage->getName() == stage->getName()) {
            return;
        }
    }
    stages.push_back(stage);
}

void Project::printTasks() const
{
    for (const auto& task : tasks) {
        task->printTask();
    }
}

void Project::setState(ProjectState newState)
{
    state = newState;
}

void Project::removeMember(std::shared_ptr<User> user)
{
    members.erase(std::remove(members.begin(), members.end(), user), members.end());
}

const std::vector<std::shared_ptr<Stage>>& Project::getStages() const
{
    return stages;
}

const std::vector<std::shared_ptr<User>>& Project::getMembers() const
{
    return members;
}

const std::vector<std::shared_ptr<Task>>& Project::getTasks() const
{
    return tasks;
}

std::shared_ptr<Task> Project::getTaskById(const std::string& taskId) const
{
    for (const auto& task : tasks) {
        if (task->getID() == taskId) {
            return task;
        }
    }
    return nullptr;
}

std::shared_ptr<Stage> Project::getStageByName(const std::string& stageName) const
{
    for (const auto& stage : stages) {
        if (stage->getName() == stageName) {
            return stage;
        }
    }
    return nullptr;
}

void Project::save(std::ofstream& out) const
{
    out << name << "\n";
    out << description << "\n";
    out << (int)state << "\n";

    out << members.size() << "\n";
    for (const auto& member : members) {
        out << member->getName() << "\n";
    }

    out << tasks.size() << "\n";
    for (const auto& task : tasks) {
        task->save(out);
    }

    out << stages.size() << "\n";
    for (const auto& stage : stages) {
        stage->save(out);
    }
}

void Project::load(std::ifstream& in, JiraSystem& system)
{
    std::string temp;
    std::getline(in, name);
    std::getline(in, description);
    std::getline(in, temp);
    state = static_cast<ProjectState>(std::stoi(temp));

    std::getline(in, temp);
    size_t membersCount = std::stoull(temp);
    members.clear();
    for (size_t i = 0; i < membersCount; i++) {
        std::string username;
        std::getline(in, username);
        auto user = system.getUser(username);
        if (user) members.push_back(user);
    }

    std::getline(in, temp);
    size_t tasksCount = std::stoull(temp);
    tasks.clear();
    for (size_t i = 0; i < tasksCount; i++) {
        auto task = std::make_shared<Task>("loaded", "loaded", TaskType::Task, TaskPriority::Low, TaskState::ToDo, 0, 0, 0);
        task->load(in, system);
        tasks.push_back(task);
    }

    std::getline(in, temp);
    size_t stagesCount = std::stoull(temp);
    stages.clear();
    for (size_t i = 0; i < stagesCount; i++) {
        auto stage = std::make_shared<Stage>("loaded");
        stage->load(in, system);
        stages.push_back(stage);
    }
}
