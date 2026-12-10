#ifndef TASKLIST_H
#define TASKLIST_H

#include <string>
#include <vector>

// Ek task ka node (singly linked list ka hissa)
struct Task {
    int id;
    std::string title;
    std::string description;
    int priority;        // 1 = High, 2 = Medium, 3 = Low
    bool completed;
    Task* next;          // agla node
};

// Manually banayi hui singly linked list (STL list use nahi hui)
class TaskList {
private:
    Task* head;
    int nextId;
    int count;

    Task* createNode(const std::string& title, const std::string& desc, int priority);

public:
    TaskList();
    ~TaskList();
    TaskList(const TaskList&) = delete;
    TaskList& operator=(const TaskList&) = delete;

    int  addTask(const std::string& title, const std::string& desc, int priority);
    bool insertTask(int position, const std::string& title, const std::string& desc,
                    int priority, int& newId);          // position 1 se shuru
    bool deleteTask(int id);
    Task* searchTask(int id) const;
    bool markCompleted(int id);
    void reverse();
    void clear();

    int  size() const { return count; }
    std::vector<Task> toVector() const;                 // display ke liye copy

    bool saveToFile(const std::string& path) const;
    bool loadFromFile(const std::string& path);
};

#endif
