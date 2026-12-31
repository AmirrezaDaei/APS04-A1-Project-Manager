# Project Manager

A command-line project management system written in C++20. It provides a simple way to define tasks, register employees, assign work, complete tasks, and generate reports about the current state of a project.

The project was built as an advanced programming exercise focused on using standard containers and iterators, organizing code into small single-purpose functions, and producing precise command-line output.

## Purpose

The system models a small project workflow with three task states:

- **TODO** — a task that has been created but not assigned to anyone yet.
- **ONGOING** — a task that has been assigned to at least one employee and is in progress.
- **DONE** — a task that has been completed.

Lower numeric priority means higher importance, so a task with priority `1` should be handled before a task with priority `5`.

## Features

- Create tasks with a name and priority.
- Register employees.
- Assign a task to one employee at a time; a task can be assigned to multiple employees through repeated assignments.
- Automatically move a task from **TODO** to **ONGOING** when it receives its first employee.
- Add additional employees to an already **ONGOING** task.
- Finish an ongoing task and update the task and employee records.
- Report overall task counts.
- Report all ongoing tasks, ordered by priority and then by task name, with their assigned employees sorted alphabetically.
- Report an individual employee's completed-task count and current tasks in assignment order.

## Project Structure

```text
.
├── manager.cpp   # Complete implementation of the system
├── README.md     # Project documentation
└── .gitignore
```

## Requirements

- A C++20-compatible compiler (the project is intended for `g++` on Linux).
- No external libraries are required.

## Build and Run

Compile the program:

```bash
g++ -std=c++20 -O2 manager.cpp -o manager
```

Run it by providing commands through standard input:

```bash
./manager < input.txt
```

The program reads whitespace-separated commands until the end of input. It can also be used interactively:

```bash
./manager
```

In interactive mode, press `Ctrl+D` to signal the end of input.

## Commands

All names are lowercase, unique, and contain no whitespace. Multi-word names use `_` as a separator.

### `add_task <task_name> <priority>`

Creates a new task in the **TODO** state with the given priority.

```text
add_task improve_db_performance 1
```

### `add_employee <employee_name>`

Registers a new employee with no completed or active tasks.

```text
add_employee misagh
```

### `assign_employee <task_name> <employee_name>`

Assigns a task to an employee.

- If the task is in **TODO**, it moves to **ONGOING** and the employee is added as its first assignee.
- If the task is already **ONGOING**, the employee is added as an additional assignee.
- Calling the command multiple times for the same task assigns it to multiple employees.

```text
assign_employee improve_db_performance misagh
```

### `finish_task <task_name>`

Marks an **ONGOING** task as **DONE**:

- The task is removed from the ongoing list and added to the completed-task count.
- For every employee assigned to the task:
  - The task is removed from their active task list.
  - Their completed-task count is incremented.

```text
finish_task improve_db_performance
```

### `report all`

Prints the number of tasks in each state.

```text
report all
```

Output format:

```text
TODO: <number_of_todo_tasks>
ONGOING: <number_of_ongoing_tasks>
DONE: <number_of_done_tasks>
```

### `report ongoing`

Prints all ongoing tasks.

- Tasks are ordered by ascending priority (lower number first).
- Tasks with the same priority are ordered alphabetically by task name.
- Employees assigned to each task are listed alphabetically and separated by `, `.
- The colon is printed immediately before the first employee name, with no space after it.

```text
report ongoing
```

Output format:

```text
<task_name> (<priority>):<employee_1>, <employee_2>
```

Example:

```text
analyze_db_performance (1):low_mist, the_person
analyze_transactions (1):the_faint_faith
amortized_analysis (2):agha_amin, agha_aryan, agha_nemati
call_product_manager (5):misagh
```

### `report employee <employee_name>`

Prints a summary for one employee followed by their current tasks.

- The summary shows how many tasks the employee has completed.
- Active tasks are listed in the order they were assigned to the employee and are numbered starting at `1`.
- If the employee has no active tasks, a message is printed instead of a list.

```text
report employee misagh
```

Output with active tasks:

```text
misagh has done 12 tasks.
misagh is currently working on these tasks:
1. integrating_components
2. tuning_db_performance
3. reviewing_latest_animes
```

Output without active tasks:

```text
misagh has done 12 tasks.
misagh is currently not working on any tasks.
```

## Example Session

Input:

```text
add_task improve_db_performance 1
add_task analyze_transactions 1
add_employee misagh
add_employee agha_amin
assign_employee improve_db_performance misagh
assign_employee improve_db_performance agha_amin
assign_employee analyze_transactions misagh
report all
report ongoing
report employee misagh
finish_task improve_db_performance
report all
report employee misagh
```

Output:

```text
TODO: 0
ONGOING: 2
DONE: 0
analyze_transactions (1):misagh
improve_db_performance (1):agha_amin, misagh
misagh has done 0 tasks.
misagh is currently working on these tasks:
1. improve_db_performance
2. analyze_transactions
TODO: 0
ONGOING: 1
DONE: 1
misagh has done 1 tasks.
misagh is currently working on these tasks:
1. analyze_transactions
```

## Implementation Overview

The program uses three core structures:

- `task_t` — task name, priority, and a list of assigned employees.
- `employee_t` — employee name, current task names, and completed-task count.
- `system_t` — the employee list, TODO task list, ONGOING task list, and global completed-task count.

It relies on `std::vector` containers and iterators, along with standard algorithms such as `std::find` and `std::sort`. Commands are dispatched to dedicated functions responsible for individual operations, including task creation, employee registration, assignments, task transitions, and reports.

## Assumptions and Notes

- The input is guaranteed to be valid and well-formed; error handling for malformed commands or unknown names is not implemented.
- Task and employee names are unique and contain no whitespace.
- A task can be assigned to multiple employees, but each `assign_employee` command assigns one employee per invocation.
- The `DONE` count in `report all` tracks completed tasks, not the sum of completed tasks across employees.
- If an unrecognized top-level command is entered, the program prints a raw dump of the current ongoing tasks, TODO tasks, and employees.
