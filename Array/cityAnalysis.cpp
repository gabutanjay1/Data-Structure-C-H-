#include "resident.hpp"

void displayEmissionByTransport(Resident city[], int size) {
    string modes[] = {"Car", "Bus", "Bicycle", "Walking", "School Bus", "Carpool"};
    int modeCount = 6;

    cout << left
         << setw(18) << "Transport"
         << setw(10) << "Count"
         << setw(20) << "Total Emission"
         << setw(20) << "Average" << endl;

    for (int i = 0; i < modeCount; i++) {
        int count = 0;
        float total = 0;

        for (int j = 0; j < size; j++) {
            if (city[j].transportMode == modes[i]) {
                count++;
                total += city[j].monthlyEmission;
            }
        }

        if (count > 0) {
            cout << left
                 << setw(18) << modes[i]
                 << setw(10) << count
                 << setw(20) << fixed << setprecision(2) << total
                 << setw(20) << total / count << endl;
        }
    }
}

void displayAgeGroupAnalysis(Resident city[], int size, string cityName) {
    string groupLabels[5] = {
        "6-17   (Children & Teenagers)",
        "18-25  (University Students / Young Adults)",
        "26-45  (Working Adults - Early Career)",
        "46-60  (Working Adults - Late Career)",
        "61-100 (Senior Citizens / Retirees)"
    };

    int groupMin[5] = {6,  18, 26, 46, 61};
    int groupMax[5] = {17, 25, 45, 60, 100};
    string modes[] = {"Car", "Bus", "Bicycle", "Walking", "School Bus", "Carpool"};
    int modeCount = 6;

    cout << "\n--- " << cityName << " ---\n";
    cout << left
         << setw(45) << "Age Group"
         << setw(8)  << "Count"
         << setw(18) << "Total CO2 (kg)"
         << setw(18) << "Avg CO2/Resident"
         << setw(15) << "Preferred Mode"
         << endl;
    cout << string(104, '-') << endl;

    for (int g = 0; g < 5; g++) {
        int count = 0;
        float totalCO2 = 0;
        int modeTally[6] = {0, 0, 0, 0, 0, 0};

        for (int i = 0; i < size; i++) {
            if (city[i].age >= groupMin[g] && city[i].age <= groupMax[g]) {
                count++;
                totalCO2 += city[i].monthlyEmission;
                for (int m = 0; m < modeCount; m++) {
                    if (city[i].transportMode == modes[m]) {
                        modeTally[m]++;
                        break;
                    }
                }
            }
        }

        string preferredMode = "N/A";
        int highest = 0;
        for (int m = 0; m < modeCount; m++) {
            if (modeTally[m] > highest) {
                highest = modeTally[m];
                preferredMode = modes[m];
            }
        }

        float avgCO2 = (count > 0) ? totalCO2 / count : 0;

        cout << left
             << setw(45) << groupLabels[g]
             << setw(8)  << count
             << fixed << setprecision(2)
             << setw(18) << totalCO2
             << setw(18) << avgCO2
             << setw(15) << preferredMode
             << endl;
    }

    cout << string(104, '-') << endl;
    cout << "Total CO2 for " << cityName << ": "
         << fixed << setprecision(2) << getTotalEmission(city, size)
         << " kg CO2/month\n";
}

void displayAgeGroupCarbonTable(Resident city[], int size, string cityName) {
    string groupLabels[5] = {
        "6-17 (Children & Teenagers)",
        "18-25 (University Students / Young Adults)",
        "26-45 (Working Adults - Early Career)",
        "46-60 (Working Adults - Late Career)",
        "61-100 (Senior Citizens / Retirees)"
    };

    int groupMin[5] = {6,  18, 26, 46, 61};
    int groupMax[5] = {17, 25, 45, 60, 100};
    string modes[] = {"Bicycle", "Walking", "School Bus", "Carpool", "Car", "Bus"};
    int modeCount = 6;

    cout << "\n=============== " << cityName << " ===============\n";

    for (int g = 0; g < 5; g++) {
        float grandTotal = 0;

        cout << "\nAge Group: " << groupLabels[g] << endl;
        cout << string(74, '-') << endl;
        cout << left
             << setw(20) << "Mode of Transport"
             << setw(10) << "Count"
             << setw(22) << "Total Emission (kg CO2)"
             << setw(20) << "Average per Resident"
             << endl;

        for (int i = 0; i < modeCount; i++) {
            int count = 0;
            float total = 0;

            for (int j = 0; j < size; j++) {
                if (city[j].age >= groupMin[g] &&
                    city[j].age <= groupMax[g] &&
                    city[j].transportMode == modes[i]) {
                    count++;
                    total += city[j].monthlyEmission;
                }
            }

            if (count > 0) {
                cout << left
                     << setw(20) << modes[i]
                     << setw(10) << count
                     << setw(22) << fixed << setprecision(2) << total
                     << setw(20) << total / count
                     << endl;
                grandTotal += total;
            }
        }

        cout << string(74, '-') << endl;
        cout << "Total Emission for Age Group: "
             << fixed << setprecision(2) << grandTotal << " kg CO2" << endl;
    }
}

void runCityAnalysis(Resident cityA[], int sizeA, Resident cityB[], int sizeB, Resident cityC[], int sizeC) {
    int subChoice;
    int cityChoice;

    do {
        cout << "\n----- CITY ANALYSIS -----\n";
        cout << "1. Age Group Analysis\n";
        cout << "2. Carbon Emission Analysis\n";
        cout << "3. Back to Main Menu\n";
        cout << "Enter your choice: ";
        cin >> cityChoice;

        if (cityChoice == 1) {
            displayAgeGroupAnalysis(cityA, sizeA, "City A - Metropolitan City");
            displayAgeGroupAnalysis(cityB, sizeB, "City B - University Town");
            displayAgeGroupAnalysis(cityC, sizeC, "City C - Suburban/Rural Area");

        } else if (cityChoice == 2) {
            cout << "\n----- CARBON EMISSION ANALYSIS -----\n";
            cout << "1. View Total Carbon Emission Per Dataset\n";
            cout << "2. View Carbon Emission Per Mode of Transport\n";
            cout << "3. Compare Emission by Age Group\n";
            cout << "4. Back\n";
            cout << "Enter your choice: ";
            cin >> subChoice;

            if (subChoice == 1) {
                cout << "\nTotal Emission:\n";
                cout << "City A (Metropolitan City): " << getTotalEmission(cityA, sizeA) << " kg CO2\n";
                cout << "City B (University Town): " << getTotalEmission(cityB, sizeB) << " kg CO2\n";
                cout << "City C (Suburban/Rural): " << getTotalEmission(cityC, sizeC) << " kg CO2\n";

            } else if (subChoice == 2) {
                cout << "\n--- City A : Metropolitan City ---\n";
                displayEmissionByTransport(cityA, sizeA);
                cout << "\n--- City B : University Town ---\n";
                displayEmissionByTransport(cityB, sizeB);
                cout << "\n--- City C : Suburban/Rural Area ---\n";
                displayEmissionByTransport(cityC, sizeC);

            } else if (subChoice == 3) {
                displayAgeGroupCarbonTable(cityA, sizeA, "City A - Metropolitan City");
                displayAgeGroupCarbonTable(cityB, sizeB, "City B - University Town");
                displayAgeGroupCarbonTable(cityC, sizeC, "City C - Suburban/Rural Area");

            } else {
                cout << "Invalid choice.\n";
            }

        } else if (cityChoice == 3) {
            cout << "Returning to main menu...\n";
        } else {
            cout << "Invalid choice.\n";
        }

    } while (cityChoice != 3);
}
