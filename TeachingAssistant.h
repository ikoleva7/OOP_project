#pragma once
#include "Stage.h"
#include "Task.h"
#include "User.h"
#include <memory>

class TeachingAssistant : public User {
public:
    TeachingAssistant(const std::string& name, const std::string& password);

    void reviewTask(std::shared_ptr<Task> task);
    void approveTask(std::shared_ptr<Task> task);
    void changeTaskPriority(std::shared_ptr<Task> task, TaskPriority newPriority);
    void startStage(std::shared_ptr<Stage> stage);
    void finishStage(std::shared_ptr<Stage> stage);
    void moveTaskToStage(std::shared_ptr<Task> task, std::shared_ptr<Stage> stage);
    void generateStageReport(std::shared_ptr<Stage> stage) const;
    void printHelp() const override;
    void save(std::ofstream& out) const override;
};
