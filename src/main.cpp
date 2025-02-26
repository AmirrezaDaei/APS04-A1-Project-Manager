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
    int doneTasks;
};

struct system_t {
    vector<employee_t> employeesList;
    vector<task_t> todoTasksList;
    vector<task_t> ongoingTasksList;
    unsigned int doneTasks;
};

void takeCommand(system_t &system, string command);
void addTask(system_t &system);
void addEmployee(system_t &system);
void assignEmployee(system_t &system);
void todoToOngoing(system_t &system, task_t task);
void finishTask(system_t &system);
void addEmployeeDone(system_t &system, task_t doneTask);
void report(system_t &system);
void reportAll(system_t system);
void reportOngoing(system_t system);
vector<employee_t>::iterator findEmployee(system_t &system, string employeeName);
void reportEmployee(system_t system);


int main() {
    string command;
    system_t system;
    system.doneTasks = 0;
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
        for(task_t task : system.ongoingTasksList) {
            cout << task.name << " " << task.priority << "\n";
        }
        cout << "todo tasks: \n";
        for(task_t task : system.todoTasksList) {
            cout << task.name << " " << task.priority << "\n";
        }
        cout << "employees:\n";
        for(employee_t employee : system.employeesList) {
            cout << employee.name << "\n";
        }
    }
}

void addTask(system_t &system) {
    task_t task;
    cin >> task.name >> task.priority;
    system.todoTasksList.push_back(task);
}

void addEmployee(system_t &system) {
    employee_t employee;
    cin >> employee.name;
    employee.doneTasks = 0;
    system.employeesList.push_back(employee);
}

void assignEmployee(system_t &system) {
    string task_name, employeeName;
    cin >> task_name >> employeeName;
    vector<task_t>::iterator todoTaskIterator = system.todoTasksList.begin();
    vector<task_t>::iterator OngoingTaskIterator = system.ongoingTasksList.begin();
    vector<employee_t>::iterator employee_it = system.employeesList.begin();
    findEmployee(system, employeeName)->tasks.push_back(task_name);
    for(OngoingTaskIterator; OngoingTaskIterator != system.ongoingTasksList.end(); OngoingTaskIterator++) {
        if(OngoingTaskIterator->name == task_name) {
            OngoingTaskIterator->employees.push_back(employeeName);
            break;
        }
    }
    for(todoTaskIterator; todoTaskIterator != system.todoTasksList.end(); todoTaskIterator++) {
        if(todoTaskIterator->name == task_name) {
            todoTaskIterator->employees.push_back(employeeName);
            todoToOngoing(system, *todoTaskIterator);
            system.todoTasksList.erase(todoTaskIterator);
            break;
        }
    }
}

void todoToOngoing(system_t &system, task_t task) {
    vector<task_t>::iterator taskIterator = system.ongoingTasksList.begin();
    for(taskIterator; taskIterator != system.ongoingTasksList.end(); taskIterator++) {
        if(task.priority < taskIterator->priority) {
            system.ongoingTasksList.insert(taskIterator, task);
            return;
        }
        else if(task.priority == taskIterator->priority && taskIterator->name > task.name) {
            system.ongoingTasksList.insert(taskIterator, task);
            return;
        }
    }
    system.ongoingTasksList.push_back(task);
}

void finishTask(system_t &system) {
    string task_name;
    cin >> task_name;
    vector<task_t>::iterator taskIterator = system.ongoingTasksList.begin();
    for(taskIterator; taskIterator != system.ongoingTasksList.end(); taskIterator++) {
        if(taskIterator->name == task_name) {
            addEmployeeDone(system, *taskIterator);
            system.ongoingTasksList.erase(taskIterator);
            system.doneTasks++;
            break;
        }
    } 
}

void addEmployeeDone(system_t &system, task_t doneTask) {
    vector<employee_t>::iterator employeeIterator;
    vector<string>::iterator taskNameIterator;
    for(string employeeName : doneTask.employees) {
        employeeIterator = findEmployee(system, employeeName);
        taskNameIterator = find(employeeIterator->tasks.begin(), employeeIterator->tasks.end(), doneTask.name);
        employeeIterator->tasks.erase(taskNameIterator);
        employeeIterator->doneTasks++;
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
    cout << "TODO: " << system.todoTasksList.size() << "\n";
    cout << "ONGOING: " << system.ongoingTasksList.size() << "\n";
    cout << "DONE: " << system.doneTasks << "\n";
}

void reportOngoing(system_t system) {
    vector<string>::iterator employeeIterator;
    for(task_t ongoingTask : system.ongoingTasksList) {
        sort(ongoingTask.employees.begin(), ongoingTask.employees.end());
        employeeIterator = ongoingTask.employees.begin();
        cout << ongoingTask.name << " (" << ongoingTask.priority << "):";
        for(employeeIterator; employeeIterator != ongoingTask.employees.end(); employeeIterator++) {
            cout << *employeeIterator;
            if(employeeIterator + 1 == ongoingTask.employees.end()) {
                break;
            }
            cout << ", ";
        }
        cout << "\n";
    }
}

void reportEmployee(system_t system) {
    string employeeName;
    int number = 1;
    cin >> employeeName;
    vector<employee_t>::iterator employee = findEmployee(system, employeeName);
    cout << employee->name << " has done " << employee->doneTasks << " tasks.\n";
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

vector<employee_t>::iterator findEmployee(system_t &system, string employeeName) {
    vector<employee_t>::iterator employee = system.employeesList.begin();
    for(employee; employee != system.employeesList.end(); employee++) {
        if(employee->name == employeeName) {
            return employee;
        }
    }
    return system.employeesList.end();
}
