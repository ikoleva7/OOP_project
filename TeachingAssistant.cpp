#include "TeachingAssistant.h"
#include <iostream>

TeachingAssistant::TeachingAssistant(const std::string& name, const std::string& password) :
    User(name, password, Role::TeachingAssistant)
{
}

void TeachingAssistant::reviewTask(std::shared_ptr<Task> task)
{
    if (!task) return;
    task->setState(TaskState::InReview);
    std::cout << "Task reviewed." << std::endl;
}

void TeachingAssistant::approveTask(std::shared_ptr<Task> task)
{
    if (!task) return;
    task->setState(TaskState::Done);
    std::cout << "Task approved." << std::endl;
}

void TeachingAssistant::changeTaskPriority(std::shared_ptr<Task> task, TaskPriority newPriority)
{
    if (!task) return;
    task->setPriority(newPriority);
    std::cout << "Priority has been updated." << std::endl;
}

void TeachingAssistant::startStage(std::shared_ptr<Stage> stage)
{
    if (!stage) return;
    stage->start();
    std::cout << "Stage '" << stage->getName() << "' started." << std::endl;
}

void TeachingAssistant::finishStage(std::shared_ptr<Stage> stage)
{
    if (!stage) return;
    stage->finish();
    std::cout << "Stage '" << stage->getName() << "' finished." << std::endl;
}

void TeachingAssistant::moveTaskToStage(std::shared_ptr<Task> task, std::shared_ptr<Stage> stage)
{
    if (!task || !stage) return;
    stage->addTask(task);
    std::cout << "Task moved to " << stage->getName() << "." << std::endl;
}

void TeachingAssistant::generateStageReport(std::shared_ptr<Stage> stage) const
{
    if (stage) stage->print();
}

void TeachingAssistant::printHelp() const
{
    User::printHelp();
    std::cout << "  list-tasks" << std::endl;
    std::cout << "  approve-task <task_id>" << std::endl;
    std::cout << "  review-task <task_id>" << std::endl;
    std::cout << "  change-priority <task_id> <priority>" << std::endl;
    std::cout << "  start-stage <stage_name>" << std::endl;
    std::cout << "  finish-stage <stage_name>" << std::endl;
    std::cout << "  stage-report [stage_name]" << std::endl;
    std::cout << "  move-task-to-stage <task_id> <stage_name>" << std::endl;
}

void TeachingAssistant::save(std::ofstream& out) const
{
    out << "TeachingAssistant\n";
    User::save(out);
}
