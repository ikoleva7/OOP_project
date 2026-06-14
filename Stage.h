#pragma once
#include "StageState.h"
#include <ctime>
#include <fstream>
#include <memory>
#include <string>
#include <vector>

class JiraSystem;
class Task;

class Stage {
    std::string name;
    std::time_t startDate;
    std::time_t endDate;
    std::vector<std::weak_ptr<Task>> tasks;
    StageState state;

    std::time_t setDate(size_t date, size_t month, size_t year);

public:
    Stage(const std::string& name);
    Stage(const std::string& name, size_t startDate, size_t startMonth, size_t startYear,
        size_t endDate, size_t endMonth, size_t endYear);

    const std::string& getName() const;
    std::time_t getStartDate() const;
    std::time_t getEndDate() const;
    StageState getState() const;
    const std::vector<std::weak_ptr<Task>>& getTasks() const;

    void setName(const std::string& name);
    void setState(StageState state);
    void print() const;
    void addTask(std::shared_ptr<Task> task);
    void removeTask(const std::string& taskID);
    bool containsTask(const std::string& taskID) const;
    void start();
    void finish();
    void save(std::ofstream& out) const;
    void load(std::ifstream& in, JiraSystem& system);
};
