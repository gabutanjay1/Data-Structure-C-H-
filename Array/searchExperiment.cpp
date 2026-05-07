#include "resident.hpp"

void runAdvancedSearchArray(Resident cityA[], int sizeA,
                            Resident cityB[], int sizeB,
                            Resident cityC[], int sizeC) {
    int typeChoice;
    cout << "\nSearch:\n";
    cout << "Enter the number desired search type:\n";
    cout << "1. By Age Group\n";
    cout << "2. By Mode of Transport\n";
    cout << "3. By Daily Distance threshold\n";
    cout << "4. By Carbon Emission threshold\n";
    cout << "5. By Resident ID\n";
    cout << "Enter here: ";
    cin >> typeChoice;

    int minAge = 0, maxAge = 100;
    string targetTransport = "";
    string targetID = "";
    float distanceThreshold = 0;
    float emissionThreshold = 0;

    if (typeChoice == 1) {
        int ageChoice;
        cout << "Which age group would you like to see?\n";
        cout << "1. Children & Teenagers (6-17)\n";
        cout << "2. Young Adults (18-25)\n";
        cout << "3. Working Adults (Early Career) (26-45)\n";
        cout << "4. Working Adults (Late Career) (46-60)\n";
        cout << "5. Senior Citizens (61-100)\n";
        cout << "Enter here -> ";
        cin >> ageChoice;

        if (ageChoice == 1) { minAge = 6;  maxAge = 17;  }
        else if (ageChoice == 2) { minAge = 18; maxAge = 25;  }
        else if (ageChoice == 3) { minAge = 26; maxAge = 45;  }
        else if (ageChoice == 4) { minAge = 46; maxAge = 60;  }
        else { minAge = 61; maxAge = 100; }

    } else if (typeChoice == 2) {
        cout << "Enter Mode (Car, Bus, Bicycle, Walking): ";
        cin >> targetTransport;

    } else if (typeChoice == 3) {
        cout << "Enter Minimum Distance (km): ";
        cin >> distanceThreshold;

    } else if (typeChoice == 4) {
        cout << "Enter Minimum Monthly Carbon Emission (kg CO2): ";
        cin >> emissionThreshold;

    } else if (typeChoice == 5) {
        cout << "Enter Resident ID to search: ";
        cin >> targetID;
    }

    auto start = chrono::high_resolution_clock::now();
    int totalRows = 0;

    Resident* allCities[] = {cityA, cityB, cityC};
    int sizes[] = {sizeA, sizeB, sizeC};

    cout << "\n--------------------------------------------\n";
    cout << "Iterative Search Results:\n";
    cout << "--------------------------------------------\n";

    for (int c = 0; c < 3; c++) {
        Resident* currentCity = allCities[c];
        for (int i = 0; i < sizes[c]; i++) {
            bool match = false;

            if (typeChoice == 1 && currentCity[i].age >= minAge && currentCity[i].age <= maxAge)
                match = true;
            else if (typeChoice == 2 && currentCity[i].transportMode == targetTransport)
                match = true;
            else if (typeChoice == 3 && currentCity[i].dailyDistance >= distanceThreshold)
                match = true;
            else if (typeChoice == 4 && currentCity[i].monthlyEmission >= emissionThreshold)
                match = true;
            else if (typeChoice == 5 && currentCity[i].residentID == targetID)
                match = true;

            if (match) {
                cout << "ID: "       << currentCity[i].residentID
                     << ", Transport: " << currentCity[i].transportMode
                     << ", Distance: "  << currentCity[i].dailyDistance
                     << ", Emission: "  << currentCity[i].monthlyEmission << endl;
                totalRows++;
            }
        }
    }

    auto stop = chrono::high_resolution_clock::now();
    auto duration = chrono::duration_cast<chrono::microseconds>(stop - start);

    cout << "\n--------------------------------------------\n";
    cout << "Time complexity for Iterative Search: " << duration.count() << " microseconds\n";

    size_t MemoryUsage = sizeof(typeChoice) + sizeof(minAge) + sizeof(maxAge)
                       + sizeof(targetTransport) + sizeof(distanceThreshold)
                       + sizeof(totalRows);

    cout << "Memory used by search logic: " << MemoryUsage << " bytes\n";
    cout << "Total Rows Found: " << totalRows << "\n";
    cout << "Big O notation: O(n)\n";
}
