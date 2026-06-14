#include "Student.h"

Student::Student(const std::string& name, const std::string& password) : User(name, password, Role::Student)
{
}

void Student::joinProject(std::shared_ptr<Project> project)
{
    if (!project) {
        throw std::invalid_argument("Project can't be null.");
    }

    for (const auto& ptr : joinedProjects) {
        auto currentProject = ptr.lock();
        if (currentProject && currentProject->getName() == project->getName()) {
            return;
        }
    }

    joinedProjects.push_back(project);
    project->addMember(shared_from_this());
}

void Student::listProjects() const
{
    if (joinedProjects.empty()) {
        std::cout << "You haven't joined any projects." << std::endl;
        return;
    }

    for (const auto& ptr : joinedProjects) {
        auto project = ptr.lock();
        if (project) project->printProj();
    }
}

void Student::listAllTasks() const
{
    for (const auto& ptr : joinedProjects) {
        auto project = ptr.lock();
        if (project) {
            std::cout << "Project name: " << project->getName() << std::endl;
            project->printTasks();
        }
    }
}

void Student::createTask(std::shared_ptr<Project> project, const std::string& title, const std::string& description,
    TaskType type, TaskPriority priority, TaskState state, size_t date, size_t month, size_t year)
{
    if (!project) throw std::invalid_argument("Project not found.");

    auto newTask = std::make_shared<Task>(title, description, type, priority, state, date, month, year);
    project->addTask(newTask);
}

void Student::takeTask(std::shared_ptr<Task> task)
{
    if (!task) throw std::invalid_argument("Task can't be null.");
    task->setAssignee(shared_from_this());
}

void Student::changeState(std::shared_ptr<Task> task, TaskState state)
{
    if (!task) throw std::invalid_argument("Task can't be null.");
    task->setState(state);
}

void Student::addCommentToTask(std::shared_ptr<Task> task, const std::string& description)
{
    if (!task) throw std::invalid_argument("Task can't be null.");
    task->addComment(shared_from_this(), description);
}

void Student::listPersonalTasks() const
{
    int completedTasks = 0;
    int inProgressTasks = 0;

    for (const auto& ptr : joinedProjects) {
        auto project = ptr.lock();
        if (!project) continue;

        for (const auto& task : project->getTasks()) {
            auto assignee = task->getAssignee();
            if (assignee && assignee->getName() == getName()) {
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

void Student::listUpcomingTasks() const
{
    for (const auto& ptr : joinedProjects) {
        auto project = ptr.lock();
        if (!project) continue;

        for (const auto& task : project->getTasks()) {
            auto assignee = task->getAssignee();
            if (assignee && assignee->getName() == getName() && !task->isOverdue()) {
                task->printTask();
            }
        }
    }
}

void Student::searchTasks(const std::string& keyword) const
{
    for (const auto& ptr : joinedProjects) {
        auto project = ptr.lock();
        if (!project) continue;

        for (const auto& task : project->getTasks()) {
            if (task->getTitle().find(keyword) != std::string::npos ||
                task->getDescription().find(keyword) != std::string::npos) {
                task->printTask();
            }
        }
    }
}

void Student::filterTasksByPriority(TaskPriority priority) const
{
    for (const auto& ptr : joinedProjects) {
        auto project = ptr.lock();
        if (!project) continue;

        for (const auto& task : project->getTasks()) {
            if (task->getPriority() == priority) {
                task->printTask();
            }
        }
    }
}

void Student::printStudentInfo() const
{
    listPersonalTasks();
}

void Student::printHelp() const
{
    User::printHelp();
    std::cout << "  join-project <project_name>" << std::endl;
    std::cout << "  list-projects" << std::endl;
    std::cout << "  list-tasks" << std::endl;
    std::cout << "  create-task <project> <type> <priority>" << std::endl;
    std::cout << "  assign-task <task_id>" << std::endl;
    std::cout << "  change-status <task_id> <status>" << std::endl;
    std::cout << "  add-comment <task_id>" << std::endl;
    std::cout << "  my-tasks" << std::endl;
    std::cout << "  upcoming-tasks" << std::endl;
    std::cout << "  search-tasks <keyword>" << std::endl;
    std::cout << "  filter-tasks <priority>" << std::endl;
    std::cout << "  add-tag <task_id> <tag>" << std::endl;
}

void Student::save(std::ofstream& out) const
{
    out << "Student\n";
    User::save(out);
}
