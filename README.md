CampusAlert — Campus Incident Manager
A short, menu-driven C++17 program for reporting campus problems, prioritising them, assigning matching responders, tracking work and producing a summary report.
Four files in this ZIP
CampusAlert_Saad.cpp — Muhammad Saad's first source-code part.
CampusAlert_Shahmeer.cpp — Muhammad Shahmeer Hussain's second source-code part.
CampusAlert_Complete.cpp — complete program. It is exactly the two parts joined in order: `CampusAlert_Saad.cpp` followed by `CampusAlert_Shahmeer.cpp`.
README.md — this guide.
The two member files are source segments, not separate programs. For the easiest compile, compile `CampusAlert_Complete.cpp`. Do not compile the two parts separately. If your instructor asks for one combined file, the complete file is already included.
Compile and run
Linux/macOS or a terminal with g++:
```bash
g++ -std=c++17 -Wall -Wextra -pedantic CampusAlert_Complete.cpp -o CampusAlert
./CampusAlert
```
Windows:
```bash
g++ -std=c++17 -Wall -Wextra -pedantic CampusAlert_Complete.cpp -o CampusAlert.exe
CampusAlert.exe
```
Simple use
Enter the maximum number of incident records (1–500).
Select a role: Reporter, Dispatcher, or Responder.
A Reporter submits an incident or tracks it with its ID.
A Dispatcher views/searches reports, assigns responders, adds responders, closes resolved incidents, or creates a summary.
A Responder enters their responder ID to see and update their own active task.
Choose 0. Exit; data is saved automatically.
Default responder team
The program creates two example responders for each of the six categories the first time it runs—twelve default responders total. Categories are Electrical, Plumbing, Security, Medical, Fire and IT/Equipment. A report can only be assigned to a responder whose specialty matches its category, and a Busy responder cannot take another task. The Dispatcher can add more responders (up to 100 total) using Dispatcher → Add a responder. Give the generated ID to the person who will use the Responder menu. A person cannot create their own responder entry from the Responder menu.
Incident priority
`Score = category weight × 10 + people affected × 2 + (urgent ? 15 : 0)`
Weights: Electrical 3, Plumbing 2, Security 4, Medical 5, Fire 5, IT/Equipment 1. The Reporter selects Yes/No for urgent; the program does not decide urgency automatically. Score 60 or more is Critical, 35–59 High, and below 35 Normal.
Incident statuses
Open → Assigned → In Progress → Resolved → Closed. A Responder marks a task In Progress or Resolved; only a Resolved incident can be closed by the Dispatcher. A responder becomes Free when their task is marked Resolved.
Data files
The program creates these files beside the executable/current working folder:
`incidents.csv` — incident records
`responders.csv` — responder records and specialties
`summary_report.txt` — generated when Dispatcher chooses Summary report
Keep the CSV files if you want previous data to remain. If testing from scratch, back up the CSVs before deleting them; deleting them removes saved records. The program may add missing default category responders to an older responder file.
Upload to the shared GitHub repository
Extract the ZIP on your computer.
Open the team's GitHub repository and go to its main page.
Choose Add file → Upload files.
Upload all four files to the repository root and commit them. Or, for individual contribution history, Saad can commit `CampusAlert_Saad.cpp` and `README.md`, Shahmeer can commit `CampusAlert_Shahmeer.cpp`, and either member can add `CampusAlert_Complete.cpp`—make sure all four end up in the same repository.
Commit with a clear message such as `Add complete CampusAlert project`.
For a class demo, compile the complete file only. Both members should read and understand the whole program, not just their named segment, so they can explain it during the viva.
