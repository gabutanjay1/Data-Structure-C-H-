#include "residence.hpp"

void groupAnalysis(Residence* head, int minAge) {
    int maxAge;
    string groupName;

    if (minAge == 6)  { 
        groupName = "Children & Teenagers";
        maxAge = 17;  
    } else if (minAge == 18) { 
        groupName = "University Students / Young Adults"; 
        maxAge = 25;  
    } else if (minAge == 26) { 
        groupName = "Working Adults";
        maxAge = 45;  
    } else if (minAge == 46) { 
        groupName = "Working Adults (Late Career)";
        maxAge = 60;  
    } else if (minAge == 61) { 
        groupName = "Senior Citizens / Retirees";
        maxAge = 100; 
    } else { 
        groupName = "Unknown"; 
        maxAge = 0;   
    }

    double totalCarbon  = 0;
    int residentCount   = 0;
    int carCount = 0, busCount = 0, walkCount = 0, bikeCount = 0, schoolBusCount = 0, carpoolCount = 0;

    Residence* current = head;
    while (current != NULL) {
        int age = stoi(current->Age);
        if (age >= minAge && age <= maxAge) {
            float dist   = stof(current->DailyDistance);
            float factor = stof(current->CarbonEmission);
            int   days   = stoi(current->AvgDayperMonth);

            totalCarbon += (dist * factor * days);
            current->monthlyEmission = dist * factor * days;
            residentCount++;

            if (current->ModeofTransport == "Car")  carCount++;
            else if (current->ModeofTransport == "Bus")  busCount++;
            else if (current->ModeofTransport == "Walking")  walkCount++;
            else if (current->ModeofTransport == "Bicycle")  bikeCount++;
            else if (current->ModeofTransport == "School Bus") schoolBusCount++;
            else if (current->ModeofTransport == "Carpool") carpoolCount++;
        }
        current = current->next;
    }

    string preferred = "N/A";
    int maxVal = 0;
    if (carCount > maxVal) { maxVal = carCount; preferred = "Car"; }
    if (busCount > maxVal) { maxVal = busCount; preferred = "Bus"; }
    if (walkCount > maxVal) { maxVal = walkCount; preferred = "Walking"; }
    if (bikeCount > maxVal) { maxVal = bikeCount; preferred = "Bicycle"; }
    if (schoolBusCount > maxVal) { maxVal = schoolBusCount; preferred = "School Bus"; }
    if (carpoolCount > maxVal) { maxVal = carpoolCount; preferred = "Carpool"; }

    double average = (residentCount > 0) ? (totalCarbon / residentCount) : 0;

    cout << "==========================================" << endl;
    cout << "ANALYSIS FOR: " << groupName << endl;
    cout << "==========================================" << endl;
    cout << "Total Residents: " << residentCount << endl;
    cout << "Most Preferred Transport: " << preferred     << endl;
    cout << "Total Carbon Emission: " << totalCarbon   << " kg CO2" << endl;
    cout << "Average Emission per Resident: " << average     << " kg CO2" << endl << endl;
}

void runAllGroups(Residence* head, string cityName) {
    cout << "\n>>> FULL REPORT FOR " << cityName << " <<<" << endl;
    groupAnalysis(head, 6);
    groupAnalysis(head, 18);
    groupAnalysis(head, 26);
    groupAnalysis(head, 46);
    groupAnalysis(head, 61);
}

void groupAnalysisCombined(Residence* hA, Residence* hB, Residence* hC, int minAge) {
    int maxAge;
    string groupName;

    if (minAge == 6) { 
        groupName = "Children & Teenagers"; 
        maxAge = 17;
    } else if (minAge == 18) { 
        groupName = "University Students / Young Adults";
        maxAge = 25;
    } else if (minAge == 26) { 
        groupName = "Working Adults";                    
        maxAge = 45;  
    } else if (minAge == 46) { 
        groupName = "Working Adults (Late Career)";      
        maxAge = 60;  
    } else if (minAge == 61) { 
        groupName = "Senior Citizens / Retirees";        
        maxAge = 100; 
    } else { 
        groupName = "Unknown Age Group"; 
        maxAge = 0;   
    }

    double totalCarbon  = 0;
    int residentCount   = 0;
    int carCount = 0, busCount = 0, walkCount = 0, bikeCount = 0, schoolBusCount = 0, carpoolCount = 0;

    Residence* currentHeads[] = {hA, hB, hC};

    for (int i = 0; i < 3; i++) {
        Residence* current = currentHeads[i];
        while (current != NULL) {
            int age = stoi(current->Age);
            if (age >= minAge && age <= maxAge) {
                float dist   = stof(current->DailyDistance);
                float factor = stof(current->CarbonEmission);
                int   days   = stoi(current->AvgDayperMonth);

                totalCarbon += (dist * factor * days);
                residentCount++;

                if (current->ModeofTransport == "Car")  carCount++;
                else if (current->ModeofTransport == "Bus")   busCount++;
                else if (current->ModeofTransport == "Walking") walkCount++;
                else if (current->ModeofTransport == "Bicycle") bikeCount++;
                else if (current->ModeofTransport == "School Bus") schoolBusCount++;
                else if (current->ModeofTransport == "Carpool") carpoolCount++;
            }
            current = current->next;
        }
    }

    string preferred = "N/A";
    int maxVal = 0;
    if (carCount > maxVal) { maxVal = carCount; preferred = "Car"; }
    if (busCount > maxVal) { maxVal = busCount; preferred = "Bus"; }
    if (walkCount > maxVal) { maxVal = walkCount; preferred = "Walking"; }
    if (bikeCount > maxVal) { maxVal = bikeCount; preferred = "Bicycle"; }
    if (schoolBusCount > maxVal) { maxVal = schoolBusCount; preferred = "School Bus"; }
    if (carpoolCount > maxVal) { maxVal = carpoolCount; preferred = "Carpool"; }

    double average = (residentCount > 0) ? (totalCarbon / residentCount) : 0;

    cout << "==========================================" << endl;
    cout << "ANALYSIS FOR: " << groupName << endl;
    cout << "==========================================" << endl;
    cout << "Total Residents: " << residentCount << endl;
    cout << "Most Preferred Transport: " << preferred << endl;
    cout << "Total Carbon Emission: " << totalCarbon << " kg CO2" << endl;
    cout << "Average Emission per Resident: " << average << " kg CO2" << endl << endl;
}

void displayEmissionByTransportLinkedList(Residence* head, string cityName) {
    string modes[] = {"Car", "Bus", "Bicycle", "Walking", "School Bus", "Carpool"};
    int modeCount  = 6;

    cout << "\n==============================================" << endl;
    cout << "CARBON EMISSION BY TRANSPORT: " << cityName     << endl;
    cout << "==============================================" << endl;
    cout << left << setw(20) << "Mode of Transport"
         << setw(10) << "Count"
         << setw(24) << "Total Emission"
         << setw(22) << "Average per Resident" << endl;
    cout << string(76, '-') << endl;

    for (int i = 0; i < modeCount; i++) {
        int count    = 0;
        double total = 0;

        Residence* current = head;
        while (current != NULL) {
            if (current->ModeofTransport == modes[i]) {
                count++;
                total += calculateNodeEmission(current);
            }
            current = current->next;
        }

        if (count > 0) {
            cout << left << setw(20) << modes[i]
                 << setw(10) << count
                 << setw(24) << fixed << setprecision(2) << total
                 << setw(22) << fixed << setprecision(2) << (total / count)
                 << endl;
        }
    }
}

string getAgeGroupName(int minAge) {
    if (minAge == 6)  return "6-17 (Children & Teenagers)";
    else if (minAge == 18) return "18-25 (University Students)";
    else if (minAge == 26) return "26-45 (Working Adults)";
    else if (minAge == 46) return "46-60 (Late Career Adults)";
    else if (minAge == 61) return "61+ (Senior Citizens)";
    else return "Unknown";
}

void displayAgeGroupCarbonTable(Residence* head, int minAge) {
    int maxAge;
    if (minAge == 6)  maxAge = 17;
    else if (minAge == 18) maxAge = 25;
    else if (minAge == 26) maxAge = 45;
    else if (minAge == 46) maxAge = 60;
    else maxAge = 100;

    string groupName = getAgeGroupName(minAge);
    string modes[]   = {"Bicycle", "Walking", "School Bus", "Carpool", "Car", "Bus"};
    int modeCount    = 6;
    double grandTotal = 0;

    cout << "\nAge Group: " << groupName << endl;
    cout << string(74, '-') << endl;
    cout << left << setw(20) << "Mode of Transport"
         << setw(10) << "Count"
         << setw(24) << "Total Emission (kg CO2)"
         << setw(22) << "Average per Resident" << endl;
    cout << string(74, '-') << endl;

    for (int i = 0; i < modeCount; i++) {
        int count    = 0;
        double total = 0;

        Residence* current = head;
        while (current != NULL) {
            int age = stoi(current->Age);
            if (age >= minAge && age <= maxAge && current->ModeofTransport == modes[i]) {
                count++;
                total += calculateNodeEmission(current);
            }
            current = current->next;
        }

        if (count > 0) {
            cout << left << setw(20) << modes[i]
                 << setw(10) << count
                 << setw(24) << fixed << setprecision(2) << total
                 << setw(22) << fixed << setprecision(2) << (total / count)
                 << endl;
            grandTotal += total;
        }
    }

    cout << string(74, '-') << endl;
    cout << "Total Emission for Age Group: " << fixed << setprecision(2) << grandTotal << " kg CO2" << endl;
}

void runCarbonAgeGroupReport(Residence* head, string cityName) {
    cout << "\n==============================================" << endl;
    cout << "CARBON EMISSION BY AGE GROUP: " << cityName     << endl;
    cout << "==============================================" << endl;

    displayAgeGroupCarbonTable(head, 6);
    displayAgeGroupCarbonTable(head, 18);
    displayAgeGroupCarbonTable(head, 26);
    displayAgeGroupCarbonTable(head, 46);
    displayAgeGroupCarbonTable(head, 61);
}

void runCityAnalysis(Residence* headA, Residence* headB, Residence* headC) {
    int subChoice;
    do {
        cout << "\n----- CITY ANALYSIS -----\n";
        cout << "1. Age Group Analysis\n";
        cout << "2. Carbon Emission Analysis\n";
        cout << "3. Back to Main Menu\n";
        cout << "Enter your choice: ";
        cin >> subChoice;

        if (subChoice == 1) {
            int cityChoice;

            cout << "\nWhich city?\n";
            cout << "1 - Metropolitan City\n";
            cout << "2 - University Town\n";
            cout << "3 - Suburban/Rural Area\n";
            cout << "4 - All Cities\n";
            cout << "Enter your choice: ";
            cin >> cityChoice;

            if (cityChoice == 1) {
                runAllGroups(headA, "City A - Metropolitan City");
            } else if (cityChoice == 2) {
                runAllGroups(headB, "City B - University Town");
            } else if (cityChoice == 3) {
                runAllGroups(headC, "City C - Suburban/Rural Area");
            } else if (cityChoice == 4) {
                cout << "--- Combined Dataset Analysis for All Cities: ---\n";
                groupAnalysisCombined(headA, headB, headC, 6);
                groupAnalysisCombined(headA, headB, headC, 18);
                groupAnalysisCombined(headA, headB, headC, 26);
                groupAnalysisCombined(headA, headB, headC, 46);
                groupAnalysisCombined(headA, headB, headC, 61);
            } else {
                cout << "Invalid choice.\n";
            }

        } else if (subChoice == 2) {
            int carbonChoice;
            do {
                cout << "\n--- CARBON EMISSION ANALYSIS ---\n";
                cout << "1. View Total Carbon Emission Per Dataset\n";
                cout << "2. View Carbon Emission Per Mode of Transport\n";
                cout << "3. Compare Emission by Age Group\n";
                cout << "4. Back\n";
                cout << "Enter your choice: ";
                cin >> carbonChoice;

                if (carbonChoice == 1) {
                    cout << "\n==== TOTAL CARBON EMISSION PER DATASET =====\n";
                    cout << "Metropolitan City: " << getTotalEmissionLinkedList(headA) << " kg CO2\n";
                    cout << "University Town:   " << getTotalEmissionLinkedList(headB) << " kg CO2\n";
                    cout << "Suburban/Rural:    " << getTotalEmissionLinkedList(headC) << " kg CO2\n";
                } else if (carbonChoice == 2) {
                    displayEmissionByTransportLinkedList(headA, "Metropolitan City");
                    displayEmissionByTransportLinkedList(headB, "University Town");
                    displayEmissionByTransportLinkedList(headC, "Suburban/Rural Area");
                } else if (carbonChoice == 3) {
                    runCarbonAgeGroupReport(headA, "Metropolitan City");
                    runCarbonAgeGroupReport(headB, "University Town");
                    runCarbonAgeGroupReport(headC, "Suburban/Rural Area");
                } else if (carbonChoice == 4) {
                    cout << "Returning...\n";
                } else {
                    cout << "Invalid choice.\n";
                }
            } while (carbonChoice != 4);

        } else if (subChoice == 3) {
            cout << "Returning to main menu...\n";
        } else {
            cout << "Invalid choice.\n";
        }
    } while (subChoice != 3);
}
