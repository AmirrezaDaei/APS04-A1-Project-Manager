#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

const string ADD_TASK = "add_task";
const string ADD_EMPLOYEE = "add_employee";
const string ASSIGN_EMPLOYEE = "assign_employee";
const string FINISH_TASK = "finish_task";
const string REPORT = "report";
const string ALL = "all";
const string ONGOING = "ongoing";
const string EMPLOYEE = "employee";


struct task_t {
    string name;
    unsigned int priority;
    vector<string> employees;
};

struct employee_t {
    string name;
    vector<string> tasks;
    int done_tasks;
};

struct system_t {
    vector<employee_t> employees_list;
    vector<task_t> todo_tasks_list;
    vector<task_t> ongoing_tasks_list;
    unsigned int done_tasks;
};

void takeCommand(system_t &system, string command);
void addTask(system_t &system);
void addEmployee(system_t &system);
void assignEmployee(system_t &system);
void todoToOngoing(system_t &system, task_t task);
void finishTask(system_t &system);
void addEmployeeDone(system_t &system, task_t done_task);
void report(system_t &system);
void reportAll(system_t system);
void reportOngoing(system_t system);
vector<employee_t>::iterator findEmployee(system_t &system, string employee_name);
void reportEmployee(system_t system);


int main() {
    string command;
    system_t system;
    system.done_tasks = 0;
    while(cin >> command) {
        takeCommand(system, command);
    }
}

void takeCommand(system_t &system, string command) {
    if(command == ADD_TASK) {
        addTask(system);
    }
    else if(command == ADD_EMPLOYEE) {
        addEmployee(system);
    }
    else if(command == ASSIGN_EMPLOYEE) {
        assignEmployee(system);
    }
    else if(command == FINISH_TASK) {
        finishTask(system);
    }
    else if(command == REPORT) {
        report(system);
    }
    else {
        cout << "ongoing tasks:\n";
        for(task_t task : system.ongoing_tasks_list) {
            cout << task.name << " " << task.priority << "\n";
        }
        cout << "todo tasks: \n";
        for(task_t task : system.todo_tasks_list) {
            cout << task.name << " " << task.priority << "\n";
        }
        cout << "employees:\n";
        for(employee_t employee : system.employees_list) {
            cout << employee.name << "\n";
        }
    }
}

void addTask(system_t &system) {
    task_t task;
    cin >> task.name >> task.priority;
    system.todo_tasks_list.push_back(task);
}

void addEmployee(system_t &system) {
    employee_t employee;
    cin >> employee.name;
    employee.done_tasks = 0;
    system.employees_list.push_back(employee);
}

void assignEmployee(system_t &system) {
    string task_name, employee_name;
    cin >> task_name >> employee_name;
    vector<task_t>::iterator todo_task_it = system.todo_tasks_list.begin();
    vector<task_t>::iterator ongoing_task_it = system.ongoing_tasks_list.begin();
    vector<employee_t>::iterator employee_it = system.employees_list.begin();
    findEmployee(system, employee_name)->tasks.push_back(task_name);
    for(ongoing_task_it; ongoing_task_it != system.ongoing_tasks_list.end(); ongoing_task_it++) {
        if(ongoing_task_it->name == task_name) {
            ongoing_task_it->employees.push_back(employee_name);
            break;
        }
    }
    for(todo_task_it; todo_task_it != system.todo_tasks_list.end(); todo_task_it++) {
        if(todo_task_it->name == task_name) {
            todo_task_it->employees.push_back(employee_name);
            todoToOngoing(system, *todo_task_it);
            system.todo_tasks_list.erase(todo_task_it);
            break;
        }
    }
}

void todoToOngoing(system_t &system, task_t task) {
    vector<task_t>::iterator task_iterator = system.ongoing_tasks_list.begin();
    for(task_iterator; task_iterator != system.ongoing_tasks_list.end(); task_iterator++) {
        if(task.priority < task_iterator->priority) {
            system.ongoing_tasks_list.insert(task_iterator, task);
            return;
        }
        else if(task.priority == task_iterator->priority && task_iterator->name > task.name) {
            system.ongoing_tasks_list.insert(task_iterator, task);
            return;
        }
    }
    system.ongoing_tasks_list.push_back(task);
}

void finishTask(system_t &system) {
    string task_name;
    cin >> task_name;
    vector<task_t>::iterator task_iterator = system.ongoing_tasks_list.begin();
    for(task_iterator; task_iterator != system.ongoing_tasks_list.end(); task_iterator++) {
        if(task_iterator->name == task_name) {
            addEmployeeDone(system, *task_iterator);
            system.ongoing_tasks_list.erase(task_iterator);
            system.done_tasks++;
            break;
        }
    } 
}

void addEmployeeDone(system_t &system, task_t done_task) {
    vector<employee_t>::iterator employee_iterator;
    vector<string>::iterator task_name_iterator;
    for(string employee_name : done_task.employees) {
        employee_iterator = findEmployee(system, employee_name);
        task_name_iterator = find(employee_iterator->tasks.begin(), employee_iterator->tasks.end(), done_task.name);
        employee_iterator->tasks.erase(task_name_iterator);
        employee_iterator->done_tasks++;
    }
}

void report(system_t &system) {
    string command;
    cin >> command;
    if(command == ONGOING) {
        reportOngoing(system);
    }
    else if(command == ALL) {
        reportAll(system);
    }
    else if(command == EMPLOYEE) {
        reportEmployee(system);
    }
}

void reportAll(system_t system) {
    cout << "TODO: " << system.todo_tasks_list.size() << "\n";
    cout << "ONGOING: " << system.ongoing_tasks_list.size() << "\n";
    cout << "DONE: " << system.done_tasks << "\n";
}

void reportOngoing(system_t system) {
    vector<string>::iterator employee_iterator;
    for(task_t ongoing_task : system.ongoing_tasks_list) {
        sort(ongoing_task.employees.begin(), ongoing_task.employees.end());
        employee_iterator = ongoing_task.employees.begin();
        cout << ongoing_task.name << " (" << ongoing_task.priority << "):";
        for(employee_iterator; employee_iterator != ongoing_task.employees.end(); employee_iterator++) {
            cout << *employee_iterator;
            if(employee_iterator + 1 == ongoing_task.employees.end()) {
                break;
            }
            cout << ", ";
        }
        cout << "\n";
    }
}

void reportEmployee(system_t system) {
    string employee_name;
    int number = 1;
    cin >> employee_name;
    vector<employee_t>::iterator employee = findEmployee(system, employee_name);
    cout << employee->name << " has done " << employee->done_tasks << " tasks.\n";
    if(employee->tasks.size() == 0) {
        cout << employee->name << " is currently not working on any tasks.\n";
    }
    else {
        cout << employee->name << " is currently working on these tasks:\n";
        for(string task : employee->tasks) {
            cout << number << ". " << task << "\n";
            number++;
        }
    }
}

vector<employee_t>::iterator findEmployee(system_t &system, string employee_name) {
    vector<employee_t>::iterator employee = system.employees_list.begin();
    for(employee; employee != system.employees_list.end(); employee++) {
        if(employee->name == employee_name) {
            return employee;
        }
    }
    return system.employees_list.end();
}
