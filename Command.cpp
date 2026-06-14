#include "Command.h"
#include "JiraSystem.h"
#include "Project.h"
#include "Stage.h"
#include "Task.h"
#include "User.h"
#include <iostream>

Command::Command(const std::vector<std::string>& args) : args(args)
{
    if (!args.empty()) {
        commandName = args[0];
    }
}

bool Command::hasArguments(size_t count, const std::string& format) const
{
    if (args.size() < count) {
        std::cout << "Required format: " << format << std::endl;
        return false;
    }
    return true;
}

bool Command::requireLoggedUser(JiraSystem& system) const
{
    if (!system.getCurrentUser()) {
        std::cout << "You must be logged in." << std::endl;
        return false;
    }
    return true;
}

bool Command::requireRole(JiraSystem& system, Role role) const
{
    auto user = system.getCurrentUser();
    if (!user) {
        std::cout << "You must be logged in." << std::endl;
        return false;
    }
    if (user->getRole() != role) {
        std::cout << "You do not have permission for this command." << std::endl;
        return false;
    }
    return true;
}

bool Command::requireTaskManager(JiraSystem& system) const
{
    auto user = system.getCurrentUser();
    if (!user) {
        std::cout << "You must be logged in." << std::endl;
        return false;
    }
    if (user->getRole() != Role::TeachingAssistant && user->getRole() != Role::Lecturer) {
        std::cout << "You do not have permission for this command." << std::endl;
        return false;
    }
    return true;
}

bool Command::parseTaskType(const std::string& text, TaskType& type) const
{
    if (text == "Bug") type = TaskType::Bug;
    else if (text == "Feature") type = TaskType::Feature;
    else if (text == "Task") type = TaskType::Task;
    else if (text == "Improvement") type = TaskType::Improvement;
    else {
        std::cout << "Invalid task type. Use Bug, Feature, Task or Improvement." << std::endl;
        return false;
    }
    return true;
}

bool Command::parseTaskPriority(const std::string& text, TaskPriority& priority) const
{
    if (text == "Low") priority = TaskPriority::Low;
    else if (text == "Medium") priority = TaskPriority::Medium;
    else if (text == "High") priority = TaskPriority::High;
    else if (text == "Critical") priority = TaskPriority::Critical;
    else {
        std::cout << "Invalid priority. Use Low, Medium, High or Critical." << std::endl;
        return false;
    }
    return true;
}

bool Command::parseTaskState(const std::string& text, TaskState& state) const
{
    if (text == "ToDo") state = TaskState::ToDo;
    else if (text == "InProgress") state = TaskState::InProgress;
    else if (text == "InReview") state = TaskState::InReview;
    else if (text == "Done") state = TaskState::Done;
    else {
        std::cout << "Invalid status. Use ToDo, InProgress, InReview or Done." << std::endl;
        return false;
    }
    return true;
}

void Command::execute(JiraSystem& system)
{
    if (commandName == "login") {
        if (!hasArguments(3, "login <username> <password>")) return;
        system.login(args[1], args[2]);
    }
    else if (commandName == "logout") {
        system.logout();
    }
    else if (commandName == "help") {
        auto user = system.getCurrentUser();
        if (user) user->printHelp();
        else {
            std::cout << "Available commands:" << std::endl;
            std::cout << "  login <username> <password>" << std::endl;
            std::cout << "  help" << std::endl;
            std::cout << "  close" << std::endl;
        }
    }
    else if (commandName == "view-profile") {
        if (!requireLoggedUser(system)) return;
        system.printCurrentUserProfile();
    }
    else if (commandName == "close") {
        system.close();
    }
    else if (commandName == "register") {
        if (!requireRole(system, Role::Administrator)) return;
        if (!hasArguments(4, "register <username> <password> <role>")) return;
        system.registerUser(args[1], args[2], args[3]);
    }
    else if (commandName == "join-project") {
        if (!requireRole(system, Role::Student)) return;
        if (!hasArguments(2, "join-project <project_name>")) return;
        auto project = system.getProject(args[1]);
        if (!project) {
            std::cout << "Project not found." << std::endl;
            return;
        }
        project->addMember(system.getCurrentUser());
        std::cout << "Joined project " << project->getName() << "." << std::endl;
    }
    else if (commandName == "list-projects") {
        if (!requireLoggedUser(system)) return;
        system.printProjectsForCurrentUser();
    }
    else if (commandName == "list-tasks") {
        if (!requireLoggedUser(system)) return;
        system.printTasksForCurrentUser();
    }
    else if (commandName == "create-task") {
        if (!requireRole(system, Role::Student)) return;
        if (!hasArguments(4, "create-task <project> <type> <priority>")) return;

        auto project = system.getProject(args[1]);
        if (!project) {
            std::cout << "Project not found." << std::endl;
            return;
        }
        if (!system.isUserInProject(system.getCurrentUser(), project)) {
            std::cout << "You are not a member of this project." << std::endl;
            return;
        }

        TaskType type;
        TaskPriority priority;
        if (!parseTaskType(args[2], type) || !parseTaskPriority(args[3], priority)) return;

        std::string title;
        std::string description;
        std::cout << "Title: ";
        std::getline(std::cin, title);
        std::cout << "Description: ";
        std::getline(std::cin, description);

        try {
            auto task = std::make_shared<Task>(title, description, type, priority, TaskState::ToDo, 0, 0, 0);
            project->addTask(task);
            std::cout << "Task " << task->getID() << " created successfully." << std::endl;
        }
        catch (const std::exception& error) {
            std::cout << error.what() << std::endl;
        }
    }
    else if (commandName == "assign-task") {
        if (!requireRole(system, Role::Student)) return;
        if (!hasArguments(2, "assign-task <task_id>")) return;
        auto task = system.getTask(args[1]);
        if (!task) {
            std::cout << "Task not found." << std::endl;
            return;
        }
        task->setAssignee(system.getCurrentUser());
        std::cout << "Task assigned to you." << std::endl;
    }
    else if (commandName == "change-status") {
        if (!requireRole(system, Role::Student)) return;
        if (!hasArguments(3, "change-status <task_id> <status>")) return;
        auto task = system.getTask(args[1]);
        if (!task) {
            std::cout << "Task not found." << std::endl;
            return;
        }
        TaskState state;
        if (!parseTaskState(args[2], state)) return;
        task->setState(state);
        std::cout << "Status updated successfully." << std::endl;
    }
    else if (commandName == "add-comment") {
        if (!requireLoggedUser(system)) return;
        if (!hasArguments(2, "add-comment <task_id>")) return;
        auto task = system.getTask(args[1]);
        if (!task) {
            std::cout << "Task not found." << std::endl;
            return;
        }

        std::string content;
        std::cout << "Comment: ";
        std::getline(std::cin, content);
        try {
            task->addComment(system.getCurrentUser(), content);
            std::cout << "Comment added." << std::endl;
        }
        catch (const std::exception& error) {
            std::cout << error.what() << std::endl;
        }
    }
    else if (commandName == "my-tasks") {
        if (!requireLoggedUser(system)) return;
        system.printCurrentUserTasksReport();
    }
    else if (commandName == "upcoming-tasks") {
        if (!requireLoggedUser(system)) return;
        system.printUpcomingTasksForCurrentUser();
    }
    else if (commandName == "search-tasks") {
        if (!requireLoggedUser(system)) return;
        if (!hasArguments(2, "search-tasks <keyword>")) return;
        system.searchTasksForCurrentUser(args[1]);
    }
    else if (commandName == "filter-tasks") {
        if (!requireLoggedUser(system)) return;
        if (!hasArguments(2, "filter-tasks <priority>")) return;
        TaskPriority priority;
        if (!parseTaskPriority(args[1], priority)) return;
        system.filterTasksForCurrentUser(priority);
    }
    else if (commandName == "add-tag") {
        if (!requireRole(system, Role::Student)) return;
        if (!hasArguments(3, "add-tag <task_id> <tag>")) return;
        auto task = system.getTask(args[1]);
        if (!task) {
            std::cout << "Task not found." << std::endl;
            return;
        }
        task->addTag(args[2]);
        std::cout << "Tag added." << std::endl;
    }
    else if (commandName == "approve-task") {
        if (!requireTaskManager(system)) return;
        if (!hasArguments(2, "approve-task <task_id>")) return;
        auto task = system.getTask(args[1]);
        if (!task) {
            std::cout << "Task not found." << std::endl;
            return;
        }
        std::cout << "Task approved." << std::endl;
    }
    else if (commandName == "review-task") {
        if (!requireTaskManager(system)) return;
        if (!hasArguments(2, "review-task <task_id>")) return;
        auto task = system.getTask(args[1]);
        if (!task) {
            std::cout << "Task not found." << std::endl;
            return;
        }
        if (task->getState() != TaskState::Done) {
            task->setState(TaskState::InReview);
        }
        std::cout << "Task reviewed." << std::endl;
    }
    else if (commandName == "change-priority") {
        if (!requireTaskManager(system)) return;
        if (!hasArguments(3, "change-priority <task_id> <priority>")) return;
        auto task = system.getTask(args[1]);
        if (!task) {
            std::cout << "Task not found." << std::endl;
            return;
        }
        TaskPriority priority;
        if (!parseTaskPriority(args[2], priority)) return;
        task->setPriority(priority);
        std::cout << "Priority has been updated." << std::endl;
    }
    else if (commandName == "start-stage") {
        if (!requireTaskManager(system)) return;
        if (!hasArguments(2, "start-stage <stage_name>")) return;
        auto stage = system.getStage(args[1]);
        if (!stage) {
            stage = system.createStageForCurrentUser(args[1]);
        }
        if (!stage) return;
        stage->start();
        std::cout << "Stage '" << stage->getName() << "' started." << std::endl;
    }
    else if (commandName == "finish-stage") {
        if (!requireTaskManager(system)) return;
        if (!hasArguments(2, "finish-stage <stage_name>")) return;
        auto stage = system.getStage(args[1]);
        if (!stage) {
            std::cout << "Stage not found." << std::endl;
            return;
        }
        stage->finish();
        std::cout << "Stage '" << stage->getName() << "' finished." << std::endl;
    }
    else if (commandName == "stage-report") {
        if (!requireTaskManager(system)) return;
        std::shared_ptr<Stage> stage;
        if (args.size() >= 2) stage = system.getStage(args[1]);
        else stage = system.getActiveStageForCurrentUser();

        if (!stage) {
            std::cout << "Stage not found." << std::endl;
            return;
        }
        stage->print();
    }
    else if (commandName == "move-task-to-stage") {
        if (!requireTaskManager(system)) return;
        if (!hasArguments(3, "move-task-to-stage <task_id> <stage_name>")) return;
        auto task = system.getTask(args[1]);
        auto stage = system.getStage(args[2]);
        if (!task || !stage) {
            std::cout << "Task or Stage not found." << std::endl;
            return;
        }
        system.moveTaskToStage(task, stage);
        std::cout << "Task moved to " << stage->getName() << "." << std::endl;
    }
    else if (commandName == "list-all-projects") {
        if (!requireRole(system, Role::Lecturer)) return;
        system.printAllProjects();
    }
    else if (commandName == "list-all-tasks") {
        if (!requireRole(system, Role::Lecturer)) return;
        system.printAllTasks();
    }
    else if (commandName == "grade-task") {
        if (!requireRole(system, Role::Lecturer)) return;
        if (!hasArguments(3, "grade-task <task_id> <grade>")) return;
        auto task = system.getTask(args[1]);
        if (!task) {
            std::cout << "Task not found." << std::endl;
            return;
        }
        try {
            int grade = std::stoi(args[2]);
            task->setGrade(grade);
            std::cout << "Task graded successfully." << std::endl;
        }
        catch (const std::exception&) {
            std::cout << "Invalid grade. Use number between 2 and 6." << std::endl;
        }
    }
    else if (commandName == "student-report") {
        if (!requireRole(system, Role::Lecturer)) return;
        if (!hasArguments(2, "student-report <student_name>")) return;
        system.printStudentReport(args[1]);
    }
    else if (commandName == "finalize-project") {
        if (!requireRole(system, Role::Lecturer)) return;
        if (!hasArguments(2, "finalize-project <project_name>")) return;
        auto project = system.getProject(args[1]);
        if (!project) {
            std::cout << "Project not found." << std::endl;
            return;
        }
        project->setState(ProjectState::Finished);
        std::cout << "Project marked as Finished." << std::endl;
    }
    else if (commandName == "create-project") {
        if (!requireRole(system, Role::Administrator)) return;
        if (!hasArguments(2, "create-project <name>")) return;
        system.createProject(args[1]);
    }
    else if (commandName == "archive-project") {
        if (!requireRole(system, Role::Administrator)) return;
        if (!hasArguments(2, "archive-project <name>")) return;
        system.archiveProject(args[1]);
    }
    else if (commandName == "add-user-to-project") {
        if (!requireRole(system, Role::Administrator)) return;
        if (!hasArguments(3, "add-user-to-project <user> <project>")) return;
        auto user = system.getUser(args[1]);
        auto project = system.getProject(args[2]);
        if (!user || !project) {
            std::cout << "User or Project not found." << std::endl;
            return;
        }
        project->addMember(user);
        std::cout << user->getName() << " added to project " << project->getName() << "." << std::endl;
    }
    else if (commandName == "remove-user") {
        if (!requireRole(system, Role::Administrator)) return;
        if (!hasArguments(2, "remove-user <user>")) return;
        auto user = system.getUser(args[1]);
        if (!user) {
            std::cout << "User not found." << std::endl;
            return;
        }
        if (system.removeUser(user)) {
            std::cout << "User " << args[1] << " removed." << std::endl;
        }
    }
    else if (commandName == "save") {
        if (!requireRole(system, Role::Administrator)) return;
        system.saveToFile("jira-data.txt");
    }
    else if (commandName == "load") {
        if (!requireRole(system, Role::Administrator)) return;
        system.loadFromFile("jira-data.txt");
    }
    else {
        std::cout << "Unknown command: " << commandName << ". Type 'help' for available commands." << std::endl;
    }
}
