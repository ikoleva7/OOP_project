#include "Lecturer.h"
#include <iostream>

Lecturer::Lecturer(const std::string& name, const std::string& password) : User(name, password, Role::Lecturer)
{
}

void Lecturer::listAllProjects(const std::vector<std::shared_ptr<Project>>& systemProjects) const
{
    for (const auto& project : systemProjects) {
        project->printProj();
    }
}

void Lecturer::listAllTasks(const std::vector<std::shared_ptr<Project>>& systemProjects) const
{
    for (const auto& project : systemProjects) {
        project->printTasks();
    }
}

void Lecturer::gradeTask(std::shared_ptr<Task> task, int grade)
{
    if (task) task->setGrade(grade);
}

void Lecturer::finalizeProject(std::shared_ptr<Project> project)
{
    if (!project) return;
    project->setState(ProjectState::Finished);
    std::cout << "Project marked as Finished." << std::endl;
}

void Lecturer::studentReport(std::shared_ptr<Student> student) const
{
    if (student) student->printStudentInfo();
}

void Lecturer::reviewTask(std::shared_ptr<Task> task)
{
    if (!task) return;
    task->setState(TaskState::InReview);
    std::cout << "Task reviewed." << std::endl;
}

void Lecturer::approveTask(std::shared_ptr<Task> task)
{
    if (!task) return;
    task->setState(TaskState::Done);
    std::cout << "Task approved." << std::endl;
}

void Lecturer::changeTaskPriority(std::shared_ptr<Task> task, TaskPriority newPriority)
{
    if (!task) return;
    task->setPriority(newPriority);
    std::cout << "Priority has been updated." << std::endl;
}

void Lecturer::startStage(std::shared_ptr<Stage> stage)
{
    if (!stage) return;
    stage->start();
    std::cout << "Stage '" << stage->getName() << "' started." << std::endl;
}

void Lecturer::finishStage(std::shared_ptr<Stage> stage)
{
    if (!stage) return;
    stage->finish();
    std::cout << "Stage '" << stage->getName() << "' finished." << std::endl;
}

void Lecturer::moveTaskToStage(std::shared_ptr<Task> task, std::shared_ptr<Stage> stage)
{
    if (!task || !stage) return;
    stage->addTask(task);
    std::cout << "Task moved to " << stage->getName() << "." << std::endl;
}

void Lecturer::generateStageReport(std::shared_ptr<Stage> stage) const
{
    if (stage) stage->print();
}

void Lecturer::printHelp() const
{
    User::printHelp();
    std::cout << "  list-all-projects" << std::endl;
    std::cout << "  list-all-tasks" << std::endl;
    std::cout << "  grade-task <task_id> <grade>" << std::endl;
    std::cout << "  student-report <student_name>" << std::endl;
    std::cout << "  finalize-project <project_name>" << std::endl;
    std::cout << "  approve-task <task_id>" << std::endl;
    std::cout << "  review-task <task_id>" << std::endl;
    std::cout << "  change-priority <task_id> <priority>" << std::endl;
    std::cout << "  start-stage <stage_name>" << std::endl;
    std::cout << "  finish-stage <stage_name>" << std::endl;
    std::cout << "  stage-report [stage_name]" << std::endl;
    std::cout << "  move-task-to-stage <task_id> <stage_name>" << std::endl;
}

void Lecturer::save(std::ofstream& out) const
{
    out << "Lecturer\n";
    User::save(out);
}
