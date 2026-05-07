#include "residence.hpp"

void runSearchExperiment(Residence* headA, Residence* headB, Residence* headC) {
    int searchChoice;
    string targetTransport = "";
    string targetID = "";
    double minimumDistance = 0.0;
    double minEmission = 0.0;

    cout << "\n===== SEARCHING EXPERIMENT (LINKED LIST) =====\n";
    cout << "1. Search by Age Group\n";
    cout << "2. Search by Mode of Transport\n";
    cout << "3. Search by Daily Distance\n";
    cout << "4. Search by Monthly Carbon Emission\n";
    cout << "5. Search by Resident ID\n";
    cout << "Enter your choice: ";
    cin >> searchChoice;

    Residence* heads[] = {headA, headB, headC};
    string cityNames[] = {"Metropolitan", "University", "Suburban"};

    int totalRows = 0;
    auto start = high_resolution_clock::now();
    bool found = false;

    int minAge = 0, maxAge = 0;

    if (searchChoice == 1) {
        int ageGroup;
        cout << "\nSelect Age Category:\n";
        cout << "1. 6-17  (Children/Teens)\n";
        cout << "2. 18-25 (Uni Students)\n";
        cout << "3. 26-45 (Working Adults)\n";
        cout << "4. 46-60 (Late Career)\n";
        cout << "5. 61-100 (Seniors)\n";
        cout << "Enter choice: ";
        cin >> ageGroup;

        if (ageGroup == 1) { minAge = 6;  maxAge = 17;  }
        else if (ageGroup == 2) { minAge = 18; maxAge = 25;  }
        else if (ageGroup == 3) { minAge = 26; maxAge = 45;  }
        else if (ageGroup == 4) { minAge = 46; maxAge = 60;  }
        else { minAge = 61; maxAge = 100; }

    } else if (searchChoice == 2) {
        cout << "Enter Mode of Transport to search: ";
        cin >> targetTransport;

    } else if (searchChoice == 3) {
        cout << "Enter minimum daily distance (km): ";
        cin >> minimumDistance;

    } else if (searchChoice == 4) {
        cout << "Enter minimum monthly carbon emission (kg CO2): ";
        cin >> minEmission;

    } else if (searchChoice == 5) {
        cout << "Enter Resident ID to search: ";
        cin >> targetID;
    }

    cout << "\n" << left << setw(15) << "City" << setw(12) << "ID" << "Value/Detail" << endl;
    cout << string(45, '-') << endl;

    for (int i = 0; i < 3; i++) {
        Residence* current = heads[i];
        while (current != NULL) {
            bool   match  = false;
            string detail = "";

            if (searchChoice == 1) {
                int age = stoi(current->Age);
                if (age >= minAge && age <= maxAge) {
                    match  = true;
                    detail = current->Age + " yrs";
                }
            } else if (searchChoice == 2 && current->ModeofTransport == targetTransport) {
                match  = true;
                detail = "Mode: " + current->ModeofTransport;
            } else if (searchChoice == 3) {
                if (stod(current->DailyDistance) > minimumDistance) {
                    match  = true;
                    detail = current->DailyDistance + " km";
                }
            } else if (searchChoice == 4) {
                if (current->monthlyEmission >= minEmission) {
                    match  = true;
                    detail = to_string(current->monthlyEmission) + " kg CO2";
                }
            } else if (searchChoice == 5) {
                if (current->ResidentID == targetID) {
                    match  = true;
                    detail = "ID: " + current->ResidentID;
                }
            }

            if (match) {
                cout << left << setw(15) << cityNames[i]
                     << setw(12) << current->ResidentID
                     << detail << endl;
                found = true;
                totalRows++;
            }
            current = current->next;
        }
    }

    auto stop = high_resolution_clock::now();
    auto duration = duration_cast<microseconds>(stop - start);

    size_t logicMemory = sizeof(searchChoice) + sizeof(totalRows) + sizeof(found) + sizeof(start) + sizeof(stop) + sizeof(duration);
    size_t structuralMemory = totalRows * sizeof(Residence);
    size_t totalMemoryUsage = logicMemory + structuralMemory;

    cout << "\n--------------------------------------------\n";
    cout << "Search Time : " << duration.count() << " microseconds\n";
    cout << "Total Rows Found : " << totalRows        << " records\n";
    cout << "Total Memory Usage : " << totalMemoryUsage << " bytes\n";
    cout << "Complexity : O(n)\n";
    cout << "--------------------------------------------\n";
}
