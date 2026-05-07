#include "residence.hpp"

int main() {
    Residence* headA = NULL; Residence* tailA = NULL;
    Residence* headB = NULL; Residence* tailB = NULL;
    Residence* headC = NULL; Residence* tailC = NULL;

    processFile("../dataset1-cityA.csv", headA, tailA);
    processFile("../dataset2-cityB.csv", headB, tailB);
    processFile("../dataset3-cityC.csv", headC, tailC);

    if (headA) cout << "City A Loaded.\n"; else cout << "City A EMPTY!\n";
    if (headB) cout << "City B Loaded.\n"; else cout << "City B EMPTY!\n";
    if (headC) cout << "City C Loaded.\n"; else cout << "City C EMPTY!\n";

    int choice;

    do {
        cout << "\n========== MAIN MENU (Linked List) ===========\n";
        cout << "1. View All Datasets\n";
        cout << "2. City Analysis (Age Group & Carbon Emission)\n";
        cout << "3. Searching Experiment\n";
        cout << "4. Sort Linked List\n";
        cout << "5. Performance Analysis\n";
        cout << "6. Insights & Recommendations\n";
        cout << "7. Exit\n";
        cout << "Enter your choice: ";

        if (!(cin >> choice)) {
            cout << "Invalid input. Please enter a number.\n";
            cin.clear();
            cin.ignore(1000, '\n');
            continue;
        }

        if (choice == 1) {
            cout << "\n--- Dataset 1: City A (Metropolitan City) ---\n";
            displaylist(headA);
            cout << "\n--- Dataset 2: City B (University Town) ---\n";
            displaylist(headB);
            cout << "\n--- Dataset 3: City C (Suburban/Rural Area) ---\n";
            displaylist(headC);

        } else if (choice == 2) {
            runCityAnalysis(headA, headB, headC);

        } else if (choice == 3) {
            runSearchExperiment(headA, headB, headC);

        } else if (choice == 4) {
            runSortExperiment(headA, tailA, headB, tailB, headC, tailC);

        } else if (choice == 5) {
            runPerformanceAnalysis(headA, headB, headC);

        } else if (choice == 6) {
            insightsAndRecommendations(headA, headB, headC);

        } else if (choice == 7) {
            cout << "Exiting program...\n";

        } else {
            cout << "Invalid choice.\n";
        }

    } while (choice != 7);

    return 0;
}
