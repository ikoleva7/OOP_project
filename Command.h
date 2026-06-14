#pragma once
#include "Roles.h"
#include "TaskPriority.h"
#include "TaskState.h"
#include "TaskType.h"
#include <string>
#include <vector>

class JiraSystem;

class Command {
    std::string commandName;
    std::vector<std::string> args;

    bool hasArguments(size_t count, const std::string& format) const;
    bool requireLoggedUser(JiraSystem& system) const;
    bool requireRole(JiraSystem& system, Role role) const;
    bool requireTaskManager(JiraSystem& system) const;
    bool parseTaskType(const std::string& text, TaskType& type) const;
    bool parseTaskPriority(const std::string& text, TaskPriority& priority) const;
    bool parseTaskState(const std::string& text, TaskState& state) const;

public:
    Command(const std::vector<std::string>& args);
    void execute(JiraSystem& system);
};
