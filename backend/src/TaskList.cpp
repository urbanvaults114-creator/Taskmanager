#include "TaskList.h"
#include <fstream>
#include <sstream>

TaskList::TaskList() : head(nullptr), nextId(1), count(0) {}

TaskList::~TaskList() { clear(); }

Task* TaskList::createNode(const std::string& title, const std::string& desc, int priority) {
    Task* node = new Task;
    node->id = nextId++;
    node->title = title;
    node->description = desc;
    node->priority = (priority >= 1 && priority <= 3) ? priority : 2;
    node->completed = false;
    node->next = nullptr;
    return node;
}

// Add Task: list ke end mein
int TaskList::addTask(const std::string& title, const std::string& desc, int priority) {
    Task* node = createNode(title, desc, priority);
    if (!head) {
        head = node;
    } else {
        Task* cur = head;
        while (cur->next) cur = cur->next;
        cur->next = node;
    }
    count++;
    return node->id;
}

// Insert Task: kisi bhi position par (1 = sab se pehle)
bool TaskList::insertTask(int position, const std::string& title, const std::string& desc,
                          int priority, int& newId) {
    if (position < 1 || position > count + 1) return false;
    Task* node = createNode(title, desc, priority);
    if (position == 1) {
        node->next = head;
        head = node;
    } else {
        Task* cur = head;
        for (int i = 1; i < position - 1; i++) cur = cur->next;
        node->next = cur->next;
        cur->next = node;
    }
    count++;
    newId = node->id;
    return true;
}

// Delete Task
bool TaskList::deleteTask(int id) {
    Task* cur = head;
    Task* prev = nullptr;
    while (cur && cur->id != id) {
        prev = cur;
        cur = cur->next;
    }
    if (!cur) return false;
    if (prev) prev->next = cur->next;
    else head = cur->next;
    delete cur;
    count--;
    return true;
}

// Search Task
Task* TaskList::searchTask(int id) const {
    Task* cur = head;
    while (cur) {
        if (cur->id == id) return cur;
        cur = cur->next;
    }
    return nullptr;
}

// Mark Completed
bool TaskList::markCompleted(int id) {
    Task* t = searchTask(id);
    if (!t) return false;
    t->completed = true;
    return true;
}

// Reverse List: pointers ko ulta karna
void TaskList::reverse() {
    Task* prev = nullptr;
    Task* cur = head;
    while (cur) {
        Task* nxt = cur->next;
        cur->next = prev;
        prev = cur;
        cur = nxt;
    }
    head = prev;
}

// Memory free karna (delete)
void TaskList::clear() {
    while (head) {
        Task* tmp = head;
        head = head->next;
        delete tmp;
    }
    count = 0;
}

std::vector<Task> TaskList::toVector() const {
    std::vector<Task> out;
    for (Task* cur = head; cur; cur = cur->next) {
        Task copy = *cur;
        copy.next = nullptr;
        out.push_back(copy);
    }
    return out;
}

// Save Tasks: har line = id|priority|completed|title|description
static std::string clean(const std::string& s) {
    std::string r = s;
    for (char& c : r) if (c == '|' || c == '\n' || c == '\r') c = ' ';
    return r;
}

bool TaskList::saveToFile(const std::string& path) const {
    std::ofstream out(path.c_str());
    if (!out) return false;
    out << "NEXTID|" << nextId << "\n";
    for (Task* cur = head; cur; cur = cur->next) {
        out << cur->id << "|" << cur->priority << "|" << (cur->completed ? 1 : 0) << "|"
            << clean(cur->title) << "|" << clean(cur->description) << "\n";
    }
    return true;
}

// Load Tasks
bool TaskList::loadFromFile(const std::string& path) {
    std::ifstream in(path.c_str());
    if (!in) return false;
    clear();
    nextId = 1;
    Task* tail = nullptr;
    std::string line;
    while (std::getline(in, line)) {
        if (line.empty()) continue;
        if (line.compare(0, 7, "NEXTID|") == 0) {
            nextId = std::atoi(line.substr(7).c_str());
            continue;
        }
        std::vector<std::string> p;
        std::stringstream ss(line);
        std::string part;
        while (std::getline(ss, part, '|')) p.push_back(part);
        if (p.size() < 4) continue;
        Task* node = new Task;
        node->id = std::atoi(p[0].c_str());
        node->priority = std::atoi(p[1].c_str());
        node->completed = (p[2] == "1");
        node->title = p[3];
        node->description = p.size() > 4 ? p[4] : "";
        node->next = nullptr;
        if (!head) head = node; else tail->next = node;
        tail = node;
        count++;
        if (node->id >= nextId) nextId = node->id + 1;
    }
    return true;
}
