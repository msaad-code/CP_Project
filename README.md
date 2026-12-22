# CampusAlert

> **A simple C++ campus incident reporting and emergency response system**

CampusAlert helps a campus team record incidents, set their priority, assign the right responder, track progress, and prepare a summary report. It runs in the terminal and uses CSV/text files to keep data between runs.

---

## Table of Contents

- [Project Team](#project-team)
- [Project Files](#project-files)
- [Main Features](#main-features)
- [User Roles](#user-roles)
- [Incident Categories](#incident-categories)
- [Priority Calculation](#priority-calculation)
- [Incident Statuses](#incident-statuses)
- [Default Responders](#default-responders)
- [Compile and Run](#compile-and-run)
- [Data Files](#data-files)
- [GitHub Contribution Plan](#github-contribution-plan)

---

## Project Team

| Member | Main code contribution |
|---|---|
| **Muhammad Saad** | Input, scoring, incident reporting, tracking and search |
| **Muhammad Shahmeer Hussain** | Responder management, assignment, status handling and reports |

Both members should understand the complete project and be prepared to explain it.

## Project Files

| File | Purpose |
|---|---|
| `CampusAlert_Saad.cpp` | First source-code part (Muhammad Saad) |
| `CampusAlert_Shahmeer.cpp` | Second source-code part (Muhammad Shahmeer Hussain) |
| `CampusAlert_Complete.cpp` | Complete, ready-to-compile program |
| `README.md` | Project information and setup instructions |

The two member files are consecutive parts of the complete source file. **Compile `CampusAlert_Complete.cpp` only.** Do not compile the two parts separately.

## Main Features

- Report a campus incident and receive an automatically generated ID.
- Calculate an incident score and label it **Critical**, **High**, or **Normal**.
- Track an incident by ID; search by ID, category, status, or building.
- View incidents with higher-priority incidents listed first.
- Assign a free responder only when their specialty matches the incident category.
- Let responders mark their own assigned work **In Progress** or **Resolved**.
- Let the Dispatcher close a resolved incident.
- Add extra responders and view responder availability.
- Display a category-by-status matrix and write a summary report.
- Save incident and responder data automatically in CSV files.
- Validate menu and numeric input so incorrect entries can be tried again.

## User Roles

### Reporter

- Submit a new incident.
- Check an incident's status using its ID.

### Dispatcher

- View all incidents or search for a specific incident.
- Assign a matching, free responder.
- Add responders and view who is Free or Busy.
- Close incidents after they are Resolved.
- Generate the summary report.

### Responder

- Enter the responder ID given by the Dispatcher.
- View their active assigned task(s).
- Update a task to **In Progress** or **Resolved**.

> A responder cannot create their own responder record. The Dispatcher must add them first and share their generated ID.

## Incident Categories

| Menu choice | Category | Example |
|---:|---|---|
| 1 | Electrical | Power or wiring problem |
| 2 | Plumbing | Water leak or pipe problem |
| 3 | Security | Security concern |
| 4 | Medical | Injury or medical emergency |
| 5 | Fire | Fire or fire alarm |
| 6 | IT/Equipment | Computer or equipment fault |

A responder can only be assigned to an incident with the same specialty.

## Priority Calculation

The program calculates the score using:

```text
Score = (category weight × 10) + (people affected × 2) + urgent bonus
Urgent bonus = 15 when the Reporter selects Yes; otherwise 0
```

| Category | Weight | Starting points (weight × 10) |
|---|---:|---:|
| Electrical | 3 | 30 |
| Plumbing | 2 | 20 |
| Security | 4 | 40 |
| Medical | 5 | 50 |
| Fire | 5 | 50 |
| IT/Equipment | 1 | 10 |

| Total score | Priority |
|---:|---|
| 60 or more | **Critical** |
| 35–59 | **High** |
| Below 35 | **Normal** |

**Example:** Fire, 10 people affected, urgent = `50 + (10 × 2) + 15 = 85`, so the priority is **Critical**. The Reporter chooses whether the case is urgent; the program does not decide that automatically.

## Incident Statuses

| Status | Meaning |
|---|---|
| **Open** | Reported; no responder has been assigned yet. |
| **Assigned** | A matching responder has been assigned. |
| **In Progress** | The responder has started the task. |
| **Resolved** | The responder has completed the work. |
| **Closed** | The Dispatcher has closed the resolved incident. |

Typical flow: **Open → Assigned → In Progress → Resolved → Closed**.

## Default Responders

On first run, CampusAlert creates **two example responders for each category**—12 responders total. This gives the Dispatcher a backup when one matching responder is Busy. The Dispatcher can also add more responders, up to 100 in total.

- **Free** means the responder can be assigned a matching incident.
- **Busy** means the responder already has an active assigned task.
- A responder becomes Free when their task is marked Resolved.

## Compile and Run

You need a C++17 compiler such as `g++`. Keep the source files together in one folder.

### Linux or macOS

```bash
g++ -std=c++17 -Wall -Wextra -pedantic CampusAlert_Complete.cpp -o CampusAlert
./CampusAlert
```

### Windows with g++

```bash
g++ -std=c++17 -Wall -Wextra -pedantic CampusAlert_Complete.cpp -o CampusAlert.exe
CampusAlert.exe
```

At startup, enter how many incident records to allow (from **1 to 500**). Then choose a role from the main menu. Use **0. Exit** to save and close the program.

## Data Files

CampusAlert creates these files in the program's current folder:

| File | Contents |
|---|---|
| `incidents.csv` | Incident details, score, priority, status and assigned responder ID |
| `responders.csv` | Responder names, specialties and availability |
| `summary_report.txt` | Summary matrix and priority totals, created by the Dispatcher |

Keep the CSV files if you want to preserve records between runs. Back them up before deleting them; deleting them removes saved data.

## GitHub Contribution Plan

1. Extract the project ZIP.
2. Add all three `.cpp` files to the shared repository. Update the repository's existing `README.md` by replacing its contents with this README; do not create a second README.
3. To show each member's contribution, Muhammad Saad can commit `CampusAlert_Saad.cpp`, while Muhammad Shahmeer Hussain can commit `CampusAlert_Shahmeer.cpp` from his own GitHub account. The complete file can be committed by either member.
4. Use a clear commit message, for example: `Add CampusAlert source files and documentation`.

---

**Project:** CampusAlert · **Language:** C++17 · **Interface:** Console-based
