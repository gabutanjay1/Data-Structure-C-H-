#include "residence.hpp"

void insightsAndRecommendations(Residence* headA, Residence* headB, Residence* headC) {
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
    int modeCount   = 7;

    Residence* heads[3] = {headA, headB, headC};

    // Table 1: CO2 by age group and dataset
    cout << "\n========== INSIGHTS & RECOMMENDATIONS ==========\n";
    cout << "\n[Table 1] Total CO2 (kg/month) by Age Group & Dataset\n";
    cout << string(90, '-') << endl;
    cout << left << setw(45) << "Age Group"
         << setw(18) << "City A"
         << setw(18) << "City B"
         << setw(18) << "City C" << endl;
    cout << string(90, '-') << endl;

    int highestGroup = 0;
    double highestTotal = 0;

    for (int g = 0; g < 5; g++) {
        double totals[3] = {0, 0, 0};
        for (int c = 0; c < 3; c++) {
            Residence* current = heads[c];
            while (current != NULL) {
                int age = stoi(current->Age);
                if (age >= groupMin[g] && age <= groupMax[g])
                    totals[c] += calculateNodeEmission(current);
                current = current->next;
            }
        }

        double combined = totals[0] + totals[1] + totals[2];
        if (combined > highestTotal) { highestTotal = combined; highestGroup = g; }

        cout << left << setw(45) << groupLabels[g]
             << fixed << setprecision(2)
             << setw(18) << totals[0]
             << setw(18) << totals[1]
             << setw(18) << totals[2] << endl;
    }
    cout << string(90, '-') << endl;

    // Table 2: Preferred mode per age group (all datasets combined)
    cout << "\n[Table 2] Preferred Mode of Transport by Age Group (All Datasets Combined)\n";
    cout << string(60, '-') << endl;
    cout << left << setw(45) << "Age Group" << setw(15) << "Preferred Mode" << endl;
    cout << string(60, '-') << endl;

    int bikeGroups = 0, carGroups = 0;

    for (int g = 0; g < 5; g++) {
        int modeTally[6] = {0, 0, 0, 0, 0, 0};
        for (int c = 0; c < 3; c++) {
            Residence* current = heads[c];
            while (current != NULL) {
                int age = stoi(current->Age);
                if (age >= groupMin[g] && age <= groupMax[g]) {
                    for (int m = 0; m < modeCount; m++) {
                        if (current->ModeofTransport == modes[m]) {
                            modeTally[m]++;
                            break;
                        }
                    }
                }
                current = current->next;
            }
        }
        
        string preferred = "N/A";
        int highest = 0;
        for (int m = 0; m < modeCount; m++) {
            if (modeTally[m] > highest) { highest = modeTally[m]; preferred = modes[m]; }
        }

        if (preferred == "Bicycle") bikeGroups++;
        if (preferred == "Car")     carGroups++;

        cout << left << setw(45) << groupLabels[g] << setw(15) << preferred << endl;
    }
    
    cout << string(60, '-') << endl;

    // Key Findings
    cout << "\n[Key Findings]\n";
    cout << "- Age group contributing MOST to emissions: " << groupLabels[highestGroup] << "\n";
    cout << "- Age groups preferring Bicycle: " << bikeGroups << " group(s)\n";
    cout << "- Age groups preferring Car:     " << carGroups  << " group(s)\n";

    // Recommendations
    cout << "\n[Recommendations for City Planners]\n";
    cout << string(60, '-') << endl;
    cout << "1. " << groupLabels[highestGroup] << " produces the most CO2.\n";
    cout << "   -> Promote carpooling or public transport for this group.\n\n";
    cout << "2. Groups preferring Bicycle or Walking have near-zero emissions.\n";
    cout << "   -> Invest in cycling lanes and pedestrian-friendly infrastructure.\n\n";
    cout << "3. City A (Metropolitan) relies heavily on Cars and Buses.\n";
    cout << "   -> Expand bus frequency and introduce emission-based incentives.\n\n";
    cout << "4. City B (University Town) has younger residents with lower emissions.\n";
    cout << "   -> Sustain and reward cycling/walking culture with campus schemes.\n\n";
    cout << "5. City C (Suburban) residents travel longer distances by Car.\n";
    cout << "   -> Develop park-and-ride schemes and subsidise fuel-efficient options.\n";
    cout << string(60, '-') << endl;
}
