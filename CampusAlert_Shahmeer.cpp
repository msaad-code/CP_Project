// ---------- Part 2: Muhammad Shahmeer Hussain ----------
// Responders, assignment, status changes, statistics, and role menus.
void saveResponders(Responder *team, int count) {
    ofstream out(RESPONDER_FILE);
    if (!out) { cout << "Could not save responders.csv.\n"; return; }
    out << "id,name,specialty,busy\n";
    for (int i = 0; i < count; ++i)
        out << team[i].id << ',' << cleanField(team[i].name) << ',' << team[i].specialty << ',' << team[i].busy << '\n';
}
void loadResponders(Responder *team, int &count, Incident *items, int incidentCount) {
    ifstream in(RESPONDER_FILE); string line;
    if (in) {
        getline(in, line); // header
        while (count < MAX_RESPONDERS && getline(in, line)) {
            string f[4]; stringstream row(line); bool valid = true;
            for (int i = 0; i < 4; ++i) if (!getline(row, f[i], ',')) { valid = false; break; }
            if (!valid) { cout << "Skipped a damaged responder row.\n"; continue; }
            try {
                Responder r{}; r.id = stoi(f[0]); r.name = f[1]; r.specialty = stoi(f[2]); r.busy = false;
                if (r.id <= 0 || r.specialty < 0 || r.specialty >= CATEGORY_COUNT) continue;
                bool duplicate = false;
                for (int i = 0; i < count; ++i) if (team[i].id == r.id) duplicate = true;
                if (!duplicate) team[count++] = r;
            } catch (...) { cout << "Skipped a damaged responder row.\n"; }
        }
    }
    // Ensure two example responders exist for every specialty, including older data files.
    const string names[CATEGORY_COUNT][2] = {
        {"Ali Electrician", "Usman Electrician"}, {"Sara Plumber", "Hassan Plumber"},
        {"Omar Security", "Zain Security"}, {"Ayesha Nurse", "Maryam Nurse"},
        {"Hamza Fire Officer", "Bilal Fire Officer"}, {"Bilal IT Support", "Hira IT Support"}
    };
    for (int c = 0; c < CATEGORY_COUNT; ++c) {
        int have = 0;
        for (int i = 0; i < count; ++i) if (team[i].specialty == c) ++have;
        for (int n = have; n < 2 && count < MAX_RESPONDERS; ++n) {
            int newId = 1;
            for (int i = 0; i < count; ++i) if (team[i].id >= newId) newId = team[i].id + 1;
            team[count++] = {newId, c, names[c][n], false};
        }
    }
    // Rebuild availability from active incidents so saved busy flags cannot become stale.
    for (int i = 0; i < count; ++i) team[i].busy = false;
    for (int i = 0; i < incidentCount; ++i) {
        if (items[i].responderId != 0 && (items[i].status == 1 || items[i].status == 2))
            for (int r = 0; r < count; ++r) if (team[r].id == items[i].responderId) team[r].busy = true;
    }
}
void printResponder(const Responder &r) {
    cout << "ID " << r.id << " | " << r.name << " | " << categories[r.specialty]
         << " | " << (r.busy ? "Busy" : "Free") << '\n';
}
void addResponder(Responder *team, int &count) {
    if (count >= MAX_RESPONDERS) { cout << "Responder capacity (100) is full.\n"; return; }
    cout << "Choose this responder's specialty:\n"; showCategories();
    int specialty = readInt("Specialty number: ", 1, CATEGORY_COUNT) - 1;
    string name = readText("Responder name: ");
    int id = 1;
    for (int i = 0; i < count; ++i) if (team[i].id >= id) id = team[i].id + 1;
    team[count++] = {id, specialty, name, false};
    cout << "Responder added. Give this person responder ID " << id << ".\n";
}
void assignResponder(Incident *items, int incidentCount, Responder *team, int teamCount) {
    int id = readInt("Incident ID to assign: ", 1, 1000000000);
    Incident *incident = findIncident(items, incidentCount, id);
    if (!incident) { cout << "Incident not found.\n"; return; }
    if (incident->status == 3 || incident->status == 4) { cout << "Resolved or closed incidents cannot be assigned.\n"; return; }
    if (incident->responderId != 0) {
        cout << "This incident already has a responder. Close it or use that responder; reassignment is not available.\n"; return;
    }
    cout << "Free responders for " << categories[incident->category] << ":\n";
    bool any = false;
    for (int i = 0; i < teamCount; ++i)
        if (!team[i].busy && team[i].specialty == incident->category) { printResponder(team[i]); any = true; }
    if (!any) { cout << "No free matching responder. Add another responder or finish an active task.\n"; return; }
    int responderId = readInt("Responder ID (0 cancels): ", 0, 1000000000);
    if (responderId == 0) return;
    for (int i = 0; i < teamCount; ++i) {
        if (team[i].id == responderId && team[i].specialty == incident->category && !team[i].busy) {
            team[i].busy = true; incident->responderId = responderId; incident->status = 1;
            cout << "Assigned successfully. Incident status: Assigned.\n"; return;
        }
    }
    cout << "Assignment refused: ID is wrong, responder is busy, or specialty does not match.\n";
}
void updateResponderTask(Incident *items, int incidentCount, Responder *team, int teamCount) {
    int id = readInt("Your responder ID: ", 1, 1000000000);
    Responder *responder = nullptr;
    for (int i = 0; i < teamCount; ++i) if (team[i].id == id) responder = &team[i];
    if (!responder) { cout << "Responder ID not found. Ask the Dispatcher to add you first.\n"; return; }
    bool hasTask = false;
    for (int i = 0; i < incidentCount; ++i)
        if (items[i].responderId == id && (items[i].status == 1 || items[i].status == 2)) {
            printIncident(items[i]); hasTask = true;
        }
    if (!hasTask) { cout << "You have no active tasks.\n"; return; }
    int incidentId = readInt("Incident ID to update: ", 1, 1000000000);
    Incident *incident = findIncident(items, incidentCount, incidentId);
    if (!incident || incident->responderId != id || (incident->status != 1 && incident->status != 2)) {
        cout << "That is not your active task.\n"; return;
    }
    cout << "1. Mark In Progress\n2. Mark Resolved\n";
    int choice = readInt("Choice: ", 1, 2);
    if (choice == 1) { incident->status = 2; cout << "Status updated to In Progress.\n"; }
    else { incident->status = 3; responder->busy = false; cout << "Status updated to Resolved. Responder is now Free.\n"; }
}
void closeIncident(Incident *items, int count, Responder *team, int teamCount) {
    int id = readInt("Resolved incident ID to close: ", 1, 1000000000);
    Incident *incident = findIncident(items, count, id);
    if (!incident) { cout << "Incident not found.\n"; return; }
    if (incident->status != 3) { cout << "Only a Resolved incident can be closed.\n"; return; }
    incident->status = 4;
    for (int i = 0; i < teamCount; ++i) if (team[i].id == incident->responderId) team[i].busy = false;
    cout << "Incident closed.\n";
}
void printSummary(Incident *items, int count) {
    int matrix[CATEGORY_COUNT][STATUS_COUNT] = {}, priorityCounts[3] = {};
    for (int i = 0; i < count; ++i) { ++matrix[items[i].category][items[i].status]; ++priorityCounts[items[i].priority - 1]; }
    cout << "\nCATEGORY-BY-STATUS SUMMARY\n" << left << setw(18) << "Category";
    for (int s = 0; s < STATUS_COUNT; ++s) cout << setw(14) << statuses[s];
    cout << '\n';
    for (int c = 0; c < CATEGORY_COUNT; ++c) {
        cout << left << setw(18) << categories[c];
        for (int s = 0; s < STATUS_COUNT; ++s) cout << setw(14) << matrix[c][s];
        cout << '\n';
    }
    cout << "Priority totals: Critical " << priorityCounts[0] << ", High " << priorityCounts[1]
         << ", Normal " << priorityCounts[2] << '\n';
    int closed = 0;
    for (int i = 0; i < count; ++i) if (items[i].status == 4) ++closed;
    double percent = count ? 100.0 * closed / count : 0.0;
    ofstream out(REPORT_FILE);
    if (!out) { cout << "Could not create summary_report.txt.\n"; return; }
    out << "CampusAlert Summary\nTotal incidents: " << count << "\nClosed incidents: " << closed
        << " (" << fixed << setprecision(1) << percent << "%)\n\nCategory-by-status matrix\nCategory";
    for (int s = 0; s < STATUS_COUNT; ++s) out << ',' << statuses[s];
    out << '\n';
    for (int c = 0; c < CATEGORY_COUNT; ++c) {
        out << categories[c];
        for (int s = 0; s < STATUS_COUNT; ++s) out << ',' << matrix[c][s];
        out << '\n';
    }
    out << "\nPriority totals\nCritical," << priorityCounts[0] << "\nHigh," << priorityCounts[1]
        << "\nNormal," << priorityCounts[2] << '\n';
    cout << "Summary saved to summary_report.txt.\n";
}
void reporterMenu(Incident *items, int &count, int capacity) {
    cout << "\nREPORTER MENU\n1. Report a new incident\n2. Track an incident by ID\n0. Back\n";
    int choice = readInt("Choice: ", 0, 2);
    if (choice == 1) reportIncident(items, count, capacity);
    else if (choice == 2) trackIncident(items, count);
}
void dispatcherMenu(Incident *items, int &count, Responder *team, int &teamCount) {
    cout << "\nDISPATCHER MENU\n1. View incidents (highest priority first)\n2. Search incidents\n"
         << "3. Assign a responder\n4. Close a Resolved incident\n5. Add a responder\n6. View responders\n7. Summary report\n0. Back\n";
    int choice = readInt("Choice: ", 0, 7);
    if (choice == 1) listIncidents(items, count);
    else if (choice == 2) searchIncidents(items, count);
    else if (choice == 3) assignResponder(items, count, team, teamCount);
    else if (choice == 4) closeIncident(items, count, team, teamCount);
    else if (choice == 5) addResponder(team, teamCount);
    else if (choice == 6) {
        if (!teamCount) cout << "No responders registered.\n";
        for (int i = 0; i < teamCount; ++i) printResponder(team[i]);
    } else if (choice == 7) printSummary(items, count);
}
int main() {
    cout << "=====================================\n CAMPUSALERT: Campus Incident Manager\n=====================================\n";
    int capacity = readInt("Maximum incidents to store (1-500): ", 1, MAX_INCIDENTS);
    Incident *items = new Incident[capacity]{};
    Responder *team = new Responder[MAX_RESPONDERS]{};
    int count = 0, teamCount = 0;
    loadIncidents(items, count, capacity);
    loadResponders(team, teamCount, items, count);
    saveIncidents(items, count); saveResponders(team, teamCount);
    cout << count << " incident(s) loaded; " << teamCount << " responder(s) available.\n";
    bool running = true;
    while (running) {
        cout << "\nMAIN MENU\n1. Reporter (submit/track)\n2. Dispatcher (manage incidents)\n"
             << "3. Responder (update your task)\n0. Exit\n";
        int role = readInt("Choose a role: ", 0, 3);
        if (role == 1) reporterMenu(items, count, capacity);
        else if (role == 2) dispatcherMenu(items, count, team, teamCount);
        else if (role == 3) updateResponderTask(items, count, team, teamCount);
        else running = false;
        saveIncidents(items, count); saveResponders(team, teamCount);
    }
    delete[] items; delete[] team;
    cout << "All data saved. Goodbye!\n";
    return 0;
}
