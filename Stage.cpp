#include "Stage.h"
#include "JiraSystem.h"
#include "Task.h"
#include <iostream>

Stage::Stage(const std::string& name) : state(StageState::Planned)
{
    setName(name);
    startDate = setDate(1, 1, 2026);
    endDate = setDate(31, 12, 2026);
}

Stage::Stage(const std::string& name, size_t startDate, size_t startMonth, size_t startYear,
    size_t endDate, size_t endMonth, size_t endYear) : state(StageState::Planned)
{
    setName(name);
    std::time_t startD = setDate(startDate, startMonth, startYear);
    std::time_t endD = setDate(endDate, endMonth, endYear);
    if (startD > endD) {
        throw std::invalid_argument("Start date can't be after end date.");
    }
    this->startDate = startD;
    this->endDate = endD;
}

const std::string& Stage::getName() const
{
    return name;
}

std::time_t Stage::getStartDate() const
{
    return startDate;
}

std::time_t Stage::getEndDate() const
{
    return endDate;
}

StageState Stage::getState() const
{
    return state;
}

const std::vector<std::weak_ptr<Task>>& Stage::getTasks() const
{
    return tasks;
}

std::time_t Stage::setDate(size_t date, size_t month, size_t year)
{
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

    return std::mktime(&timeInfo);
}

void Stage::setName(const std::string& name)
{
    if (name.empty()) {
        throw std::invalid_argument("Name can't be empty.");
    }
    this->name = name;
}

void Stage::setState(StageState state)
{
    this->state = state;
}

void Stage::print() const
{
    int completedTasks = 0;
    int validTasks = 0;

    for (const auto& taskPtr : tasks) {
        auto task = taskPtr.lock();
        if (task) {
            validTasks++;
            if (task->getState() == TaskState::Done) completedTasks++;
        }
    }

    std::cout << "Stage: " << name << std::endl;
    std::cout << "Tasks: " << validTasks << std::endl;
    std::cout << "Completed: " << completedTasks << std::endl;
}

void Stage::addTask(std::shared_ptr<Task> task)
{
    if (!task) {
        throw std::invalid_argument("Task can't be null.");
    }
    if (!containsTask(task->getID())) {
        tasks.push_back(task);
    }
}

void Stage::removeTask(const std::string& taskID)
{
    auto it = tasks.begin();
    while (it != tasks.end()) {
        auto task = it->lock();
        if (task && task->getID() == taskID) {
            tasks.erase(it);
            return;
        }
        it++;
    }
    throw std::invalid_argument("Task not found.");
}

bool Stage::containsTask(const std::string& taskID) const
{
    for (const auto& ptr : tasks) {
        auto task = ptr.lock();
        if (task && task->getID() == taskID) {
            return true;
        }
    }
    return false;
}

void Stage::start()
{
    state = StageState::Active;
}

void Stage::finish()
{
    state = StageState::Finished;
}

void Stage::save(std::ofstream& out) const
{
    out << name << "\n";
    out << startDate << "\n";
    out << endDate << "\n";
    out << (int)state << "\n";

    size_t validTasks = 0;
    for (const auto& weakTask : tasks) {
        if (weakTask.lock()) validTasks++;
    }

    out << validTasks << "\n";
    for (const auto& ptr : tasks) {
        if (auto sharedTask = ptr.lock()) {
            out << sharedTask->getID() << "\n";
        }
    }
}

void Stage::load(std::ifstream& in, JiraSystem& system)
{
    std::string temp;
    std::getline(in, name);
    std::getline(in, temp);
    startDate = (std::time_t)std::stoll(temp);
    std::getline(in, temp);
    endDate = (std::time_t)std::stoll(temp);
    std::getline(in, temp);
    state = static_cast<StageState>(std::stoi(temp));

    std::getline(in, temp);
    size_t tasksCount = std::stoull(temp);
    tasks.clear();
    for (size_t i = 0; i < tasksCount; i++) {
        std::string taskId;
        std::getline(in, taskId);
        auto taskPtr = system.getTask(taskId);
        if (taskPtr) {
            tasks.push_back(taskPtr);
        }
    }
}
