#include "resident.hpp"

int main() {
    Resident cityA[MAX], cityB[MAX], cityC[MAX];
    int sizeA = 0, sizeB = 0, sizeC = 0;

    loadFromFile("../dataset1-cityA.csv", cityA, sizeA);
    loadFromFile("../dataset2-cityB.csv", cityB, sizeB);
    loadFromFile("../dataset3-cityC.csv", cityC, sizeC);

    int choice;

    do {
        cout << "\n========== MAIN MENU (Array) ==========\n";
        cout << "1. View All Data\n";
        cout << "2. City Analysis (Age Group & Carbon Emission)\n";
        cout << "3. Searching Experiments\n";
        cout << "4. Sorting Experiments\n";
        cout << "5. Performance Analysis\n";
        cout << "6. Insights & Recommendations\n";
        cout << "7. Exit\n";
        cout << "Enter your choice: ";
        cin >> choice;

        if (choice == 1) {
            cout << "\n--- City A: Metropolitan City ---\n";
            displayArray(cityA, sizeA);
            cout << "\n--- City B: University Town ---\n";
            displayArray(cityB, sizeB);
            cout << "\n--- City C: Suburban/Rural Area ---\n";
            displayArray(cityC, sizeC);

        } else if (choice == 2) {
            runCityAnalysis(cityA, sizeA, cityB, sizeB, cityC, sizeC);

        } else if (choice == 3) {
            runAdvancedSearchArray(cityA, sizeA, cityB, sizeB, cityC, sizeC);

        } else if (choice == 4) {
            runSortExperiment(cityA, sizeA, cityB, sizeB, cityC, sizeC);

        } else if (choice == 5) {
            runPerformanceAnalysis(cityA, sizeA, cityB, sizeB, cityC, sizeC);

        } else if (choice == 6) {
            insightsAndRecommendations(cityA, sizeA, cityB, sizeB, cityC, sizeC);

        } else if (choice == 7) {
            cout << "Exiting program...\n";

        } else {
            cout << "Invalid choice.\n";
        }

    } while (choice != 7);

    return 0;
}
