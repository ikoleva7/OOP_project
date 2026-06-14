#pragma once
#include "Comment.h"
#include "TaskPriority.h"
#include "TaskState.h"
#include "TaskType.h"
#include "User.h"
#include <ctime>
#include <fstream>
#include <memory>
#include <string>
#include <vector>

class JiraSystem;

class Task {
    static size_t counter;
    std::string ID;
    std::string title;
    std::string description;
    TaskType type;
    TaskPriority priority;
    TaskState state;
    std::weak_ptr<User> assignee;
    int point;
    int grade;
    std::vector<Comment> comments;
    std::vector<std::string> history;
    std::vector<std::string> tags;
    std::time_t dueDate;

public:
    Task(const std::string& title, const std::string& description, TaskType type, TaskPriority priority,
        TaskState state, size_t date, size_t month, size_t year);

    const std::string& getID() const;
    const std::string& getTitle() const;
    const std::string& getDescription() const;
    TaskType getType() const;
    TaskPriority getPriority() const;
    TaskState getState() const;
    std::shared_ptr<User> getAssignee() const;
    std::time_t getDueDate() const;
    int getPoint() const;
    int getGrade() const;
    const std::vector<Comment>& getComments() const;
    const std::vector<std::string>& getHistory() const;
    const std::vector<std::string>& getTags() const;

    void printTask() const;
    void setDueDate(size_t date, size_t month, size_t year);
    void setTitle(const std::string& title);
    bool isOverdue() const;
    void setId();
    void setAssignee(std::shared_ptr<User> user);
    void setState(TaskState newState);
    void setPriority(TaskPriority newPriority);
    void setGrade(int newGrade);
    void addComment(std::shared_ptr<User> author, const std::string& content);
    void addTag(const std::string& tag);
    void save(std::ofstream& out) const;
    void load(std::ifstream& in, JiraSystem& system);
};
