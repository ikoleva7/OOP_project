#include "Task.h"
#include "JiraSystem.h"
#include <iostream>
#include <sstream>

namespace {
std::string priorityToString(TaskPriority priority)
{
    if (priority == TaskPriority::Low) return "Low";
    if (priority == TaskPriority::Medium) return "Medium";
    if (priority == TaskPriority::High) return "High";
    return "Critical";
}

std::string stateToString(TaskState state)
{
    if (state == TaskState::ToDo) return "ToDo";
    if (state == TaskState::InProgress) return "InProgress";
    if (state == TaskState::InReview) return "InReview";
    return "Done";
}
}

size_t Task::counter = 100;

Task::Task(const std::string& title, const std::string& description, TaskType type, TaskPriority priority, TaskState state,
    size_t date, size_t month, size_t year) :
    title(title), description(description), type(type), priority(priority), state(state), point(0), grade(0)
{
    if (title.empty()) throw std::invalid_argument("Title can't be empty.");
    if (description.empty()) throw std::invalid_argument("Description can't be empty.");

    setDueDate(date, month, year);
    counter++;
    setId();
    history.push_back("Task is created.");
}

const std::string& Task::getID() const
{
    return ID;
}

const std::string& Task::getTitle() const
{
    return title;
}

const std::string& Task::getDescription() const
{
    return description;
}

TaskType Task::getType() const
{
    return type;
}

TaskPriority Task::getPriority() const
{
    return priority;
}

TaskState Task::getState() const
{
    return state;
}

std::shared_ptr<User> Task::getAssignee() const
{
    return assignee.lock();
}

std::time_t Task::getDueDate() const
{
    return dueDate;
}

int Task::getPoint() const
{
    return point;
}

int Task::getGrade() const
{
    return grade;
}

const std::vector<Comment>& Task::getComments() const
{
    return comments;
}

const std::vector<std::string>& Task::getHistory() const
{
    return history;
}

const std::vector<std::string>& Task::getTags() const
{
    return tags;
}

void Task::printTask() const
{
    std::cout << "- " << ID << " | " << title << " | " << stateToString(state)
        << " | " << priorityToString(priority);

    auto sharedAssignee = assignee.lock();
    if (sharedAssignee) std::cout << " | Assignee: " << sharedAssignee->getName();
    else std::cout << " | Unassigned";

    if (grade > 0) std::cout << " | Grade: " << grade;
    if (!tags.empty()) {
        std::cout << " | Tags: ";
        for (size_t i = 0; i < tags.size(); i++) {
            if (i > 0) std::cout << ", ";
            std::cout << tags[i];
        }
    }
    std::cout << std::endl;
    std::cout << "  " << description << std::endl;
}

void Task::setDueDate(size_t date, size_t month, size_t year)
{
    if (date == 0 && month == 0 && year == 0) {
        date = 31;
        month = 12;
        year = 2026;
    }

    if (date < 1 || month < 1 || month > 12 || year < 2000 || year > 2100) {
        throw std::invalid_argument("Invalid date.");
    }

    int daysInMonth[] = { 0, 31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31 };
    bool isLeap = (year % 4 == 0 && year % 100 != 0) || (year % 400 == 0);
    if (month == 2 && isLeap) {
        daysInMonth[2] = 29;
    }
    if (date > (size_t)daysInMonth[month]) {
        throw std::invalid_argument("There is no such day this month.");
    }

    std::tm timeInfo = {};
    timeInfo.tm_mday = (int)date;
    timeInfo.tm_mon = (int)month - 1;
    timeInfo.tm_year = (int)year - 1900;
    dueDate = std::mktime(&timeInfo);
}

void Task::setTitle(const std::string& title)
{
    if (title.empty()) {
        throw std::invalid_argument("Name can't be empty.");
    }
    history.push_back("Title changed from '" + this->title + "' to '" + title + "'.");
    this->title = title;
}

bool Task::isOverdue() const
{
    return std::time(nullptr) > dueDate;
}

void Task::setId()
{
    ID = "FMI-" + std::to_string(counter);
}

void Task::setAssignee(std::shared_ptr<User> user)
{
    if (!user) {
        throw std::invalid_argument("User pointer is null.");
    }
    assignee = user;
    history.push_back("Task assigned to: " + user->getName());
}

void Task::setState(TaskState newState)
{
    state = newState;
    history.push_back("State updated to " + stateToString(newState) + ".");
}

void Task::setPriority(TaskPriority newPriority)
{
    priority = newPriority;
    history.push_back("Priority changed to " + priorityToString(newPriority) + ".");
}


void Task::setGrade(int newGrade)
{
    if (newGrade < 2 || newGrade > 6) {
        throw std::invalid_argument("Grade must be between 2 and 6.");
    }
    grade = newGrade;
    history.push_back("Task graded with: " + std::to_string(newGrade));
}

void Task::addComment(std::shared_ptr<User> author, const std::string& content)
{
    if (!author || content.empty()) {
        throw std::invalid_argument("Comment author and content cannot be empty.");
    }
    comments.push_back(Comment(author, content));
    history.push_back("Comment added by " + author->getName());
}

void Task::addTag(const std::string& tag)
{
    if (tag.empty()) {
        throw std::invalid_argument("Tag can't be empty.");
    }
    tags.push_back(tag);
    history.push_back("Tag added: " + tag);
}

void Task::save(std::ofstream& out) const
{
    out << ID << "\n";
    out << title << "\n";
    out << description << "\n";
    out << (int)type << "\n";
    out << (int)priority << "\n";
    out << (int)state << "\n";
    out << point << "\n";
    out << grade << "\n";
    out << dueDate << "\n";

    if (auto sharedAssignee = assignee.lock()) out << sharedAssignee->getName() << "\n";
    else out << "Unassigned\n";

    out << comments.size() << "\n";
    for (const auto& comment : comments) {
        comment.save(out);
    }

    out << history.size() << "\n";
    for (const auto& item : history) {
        out << item << "\n";
    }

    out << tags.size() << "\n";
    for (const auto& tag : tags) {
        out << tag << "\n";
    }
}

void Task::load(std::ifstream& in, JiraSystem& system)
{
    std::string temp;
    std::getline(in, ID);
    std::getline(in, title);
    std::getline(in, description);

    std::getline(in, temp);
    type = static_cast<TaskType>(std::stoi(temp));
    std::getline(in, temp);
    priority = static_cast<TaskPriority>(std::stoi(temp));
    std::getline(in, temp);
    state = static_cast<TaskState>(std::stoi(temp));
    std::getline(in, temp);
    point = std::stoi(temp);
    std::getline(in, temp);
    grade = std::stoi(temp);
    std::getline(in, temp);
    dueDate = (std::time_t)std::stoll(temp);

    std::string assigneeName;
    std::getline(in, assigneeName);
    if (assigneeName != "Unassigned") assignee = system.getUser(assigneeName);
    else assignee.reset();

    std::getline(in, temp);
    size_t commentsCount = std::stoull(temp);
    comments.clear();
    for (size_t i = 0; i < commentsCount; i++) {
        Comment comment;
        comment.load(in, system);
        comments.push_back(comment);
    }

    std::getline(in, temp);
    size_t historyCount = std::stoull(temp);
    history.clear();
    for (size_t i = 0; i < historyCount; i++) {
        std::string item;
        std::getline(in, item);
        history.push_back(item);
    }

    std::getline(in, temp);
    size_t tagsCount = std::stoull(temp);
    tags.clear();
    for (size_t i = 0; i < tagsCount; i++) {
        std::string tag;
        std::getline(in, tag);
        tags.push_back(tag);
    }

    if (ID.rfind("FMI-", 0) == 0) {
        size_t number = (size_t)std::stoull(ID.substr(4));
        if (number > counter) counter = number;
    }
}
