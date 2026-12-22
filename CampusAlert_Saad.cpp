// CampusAlert - Complete source file
// C++17 console application for campus incident reporting and response.
// Part 1 (Muhammad Saad) followed by Part 2 (Muhammad Shahmeer Hussain).
#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <iomanip>
#include <limits>
#include <algorithm>
#include <cctype>
using namespace std;

const int CATEGORY_COUNT = 6;
const int STATUS_COUNT = 5;
const int MAX_INCIDENTS = 500;
const int MAX_RESPONDERS = 100;
const string INCIDENT_FILE = "incidents.csv";
const string RESPONDER_FILE = "responders.csv";
const string REPORT_FILE = "summary_report.txt";
const string categories[CATEGORY_COUNT] = {"Electrical", "Plumbing", "Security", "Medical", "Fire", "IT/Equipment"};
const string statuses[STATUS_COUNT] = {"Open", "Assigned", "In Progress", "Resolved", "Closed"};

struct Location { string building, room; };
struct Reporter { string name, phone, role; };
struct Incident {
    int id, category;
    string description;
    Location place;
    Reporter reporter;
    int people;
    bool urgent;
    int score, priority, status, responderId;
};
struct Responder { int id, specialty; string name; bool busy; };

// ---------- Part 1: Muhammad Saad ----------
// Input, scoring, incident storage, search and reporter functions.
string cleanField(string text) {
    for (char &ch : text) {
        if (ch == ',' || ch == '\n' || ch == '\r') ch = ';';
    }
    return text;
}
string readText(const string &prompt) {
    string value;
    cout << prompt;
    getline(cin, value);
    while (value.empty()) {
        cout << "Please enter a value: ";
        getline(cin, value);
    }
    return cleanField(value);
}
int readInt(const string &prompt, int low, int high) {
    string line;
    while (true) {
        cout << prompt;
        if (!getline(cin, line)) return low;
        stringstream input(line);
        int value; char extra;
        if ((input >> value) && !(input >> extra) && value >= low && value <= high) return value;
        cout << "Enter a whole number from " << low << " to " << high << ".\n";
    }
}
void showCategories() {
    for (int i = 0; i < CATEGORY_COUNT; ++i) cout << "  " << i + 1 << ". " << categories[i] << '\n';
}
void showStatuses() {
    for (int i = 0; i < STATUS_COUNT; ++i) cout << "  " << i + 1 << ". " << statuses[i] << '\n';
}
int calcScore(int category, int people, bool urgent) {
    const int weights[CATEGORY_COUNT] = {3, 2, 4, 5, 5, 1};
    return weights[category] * 10 + people * 2 + (urgent ? 15 : 0);
}
int priorityFor(int score) {
    if (score >= 60) return 1; // Critical
    if (score >= 35) return 2; // High
    return 3;                  // Normal
}
string priorityName(int priority) {
    if (priority == 1) return "Critical";
    if (priority == 2) return "High";
    return "Normal";
}
int findIndex(Incident *items, int low, int high, int id) {
    if (low > high) return -1;
    int middle = low + (high - low) / 2;
    if (items[middle].id == id) return middle;
    return id < items[middle].id ? findIndex(items, low, middle - 1, id)
                                 : findIndex(items, middle + 1, high, id);
}
Incident *findIncident(Incident *items, int count, int id) {
    int index = findIndex(items, 0, count - 1, id);
    return index < 0 ? nullptr : &items[index];
}
void sortIncidentsById(Incident *items, int count) {
    sort(items, items + count, [](const Incident &a, const Incident &b) { return a.id < b.id; });
}
void saveIncidents(Incident *items, int count) {
    ofstream out(INCIDENT_FILE);
    if (!out) { cout << "Could not save incidents.csv.\n"; return; }
    out << "id,category,description,building,room,reporterName,phone,reporterRole,people,urgent,score,priority,status,responderId\n";
    for (int i = 0; i < count; ++i) {
        const Incident &x = items[i];
        out << x.id << ',' << x.category << ',' << cleanField(x.description) << ','
            << cleanField(x.place.building) << ',' << cleanField(x.place.room) << ','
            << cleanField(x.reporter.name) << ',' << cleanField(x.reporter.phone) << ','
            << cleanField(x.reporter.role) << ',' << x.people << ',' << x.urgent << ','
            << x.score << ',' << x.priority << ',' << x.status << ',' << x.responderId << '\n';
    }
}
void loadIncidents(Incident *items, int &count, int capacity) {
    ifstream in(INCIDENT_FILE);
    if (!in) return;
    string line;
    getline(in, line); // header
    bool oldStatusFormat = line.find("reporterRole") == string::npos;
    while (count < capacity && getline(in, line)) {
        string fields[14]; stringstream row(line); bool valid = true;
        for (int i = 0; i < 14; ++i) if (!getline(row, fields[i], ',')) { valid = false; break; }
        if (!valid) { cout << "Skipped a damaged incident row.\n"; continue; }
        try {
            Incident x{};
            x.id = stoi(fields[0]); x.category = stoi(fields[1]);
            x.description = fields[2]; x.place.building = fields[3]; x.place.room = fields[4];
            x.reporter.name = fields[5]; x.reporter.phone = fields[6]; x.reporter.role = fields[7];
            x.people = stoi(fields[8]); x.urgent = stoi(fields[9]) != 0;
            x.score = stoi(fields[10]); x.priority = stoi(fields[11]);
            x.status = stoi(fields[12]); x.responderId = stoi(fields[13]);
            // Earlier CampusAlert versions used status 3 for Closed and had no Resolved state.
            if (oldStatusFormat && x.status == 3) x.status = 4;
            if (x.id <= 0 || x.category < 0 || x.category >= CATEGORY_COUNT || x.people < 0 ||
                x.status < 0 || x.status >= STATUS_COUNT || x.priority < 1 || x.priority > 3) continue;
            items[count++] = x;
        } catch (...) { cout << "Skipped a damaged incident row.\n"; }
    }
    sortIncidentsById(items, count);
}
void printIncident(const Incident &x) {
    cout << "ID " << x.id << " | " << categories[x.category] << " | " << priorityName(x.priority)
         << " | " << statuses[x.status] << " | " << x.place.building << " / " << x.place.room
         << " | " << x.description << " | responder ID: " << x.responderId << '\n';
}
void listIncidents(Incident *items, int count) {
    if (!count) { cout << "No incidents recorded yet.\n"; return; }
    int order[MAX_INCIDENTS];
    for (int i = 0; i < count; ++i) order[i] = i;
    sort(order, order + count, [items](int a, int b) {
        if (items[a].priority != items[b].priority) return items[a].priority < items[b].priority;
        return items[a].id < items[b].id;
    });
    for (int i = 0; i < count; ++i) printIncident(items[order[i]]);
}
void reportIncident(Incident *items, int &count, int capacity) {
    if (count >= capacity) { cout << "Incident storage is full. Increase the limit next time or close/retain records.\n"; return; }
    Incident x{};
    x.id = 1;
    for (int i = 0; i < count; ++i) if (items[i].id >= x.id) x.id = items[i].id + 1;
    cout << "\nChoose incident category:\n"; showCategories();
    x.category = readInt("Category number: ", 1, CATEGORY_COUNT) - 1;
    x.place.building = readText("Building: ");
    x.place.room = readText("Room or area: ");
    x.description = readText("Short description: ");
    x.reporter.name = readText("Reporter name: ");
    x.reporter.phone = readText("Phone: ");
    x.reporter.role = readText("Reporter role (Student/Staff/etc.): ");
    x.people = readInt("People affected (0-500): ", 0, 500);
    x.urgent = readInt("Is it urgent? (1 Yes, 0 No): ", 0, 1) == 1;
    x.score = calcScore(x.category, x.people, x.urgent);
    x.priority = priorityFor(x.score);
    x.status = 0; x.responderId = 0;
    items[count++] = x;
    sortIncidentsById(items, count);
    cout << "Incident saved. ID: " << x.id << " | Score: " << x.score
         << " | Priority: " << priorityName(x.priority) << " | Status: Open\n";
}
void trackIncident(Incident *items, int count) {
    int id = readInt("Incident ID: ", 1, 1000000000);
    Incident *x = findIncident(items, count, id);
    if (x) printIncident(*x); else cout << "No incident has that ID.\n";
}
void searchIncidents(Incident *items, int count) {
    cout << "Search by: 1 ID  2 Category  3 Status  4 Building\n";
    int choice = readInt("Choice: ", 1, 4); bool found = false;
    if (choice == 1) { trackIncident(items, count); return; }
    if (choice == 2) {
        showCategories(); int c = readInt("Category number: ", 1, CATEGORY_COUNT) - 1;
        for (int i = 0; i < count; ++i) if (items[i].category == c) { printIncident(items[i]); found = true; }
    } else if (choice == 3) {
        showStatuses(); int s = readInt("Status number: ", 1, STATUS_COUNT) - 1;
        for (int i = 0; i < count; ++i) if (items[i].status == s) { printIncident(items[i]); found = true; }
    } else {
        string building = readText("Building name: ");
        for (int i = 0; i < count; ++i) if (items[i].place.building == building) { printIncident(items[i]); found = true; }
    }
    if (!found) cout << "No matching incidents found.\n";
}

