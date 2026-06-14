#pragma once
#include "Project.h"
#include "Stage.h"
#include "Student.h"
#include "Task.h"
#include "User.h"
#include <memory>
#include <vector>

class Lecturer : public User {
public:
    Lecturer(const std::string& name, const std::string& password);

    void listAllProjects(const std::vector<std::shared_ptr<Project>>& systemProjects) const;
    void listAllTasks(const std::vector<std::shared_ptr<Project>>& systemProjects) const;
    void gradeTask(std::shared_ptr<Task> task, int grade);
    void finalizeProject(std::shared_ptr<Project> project);
    void studentReport(std::shared_ptr<Student> student) const;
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
