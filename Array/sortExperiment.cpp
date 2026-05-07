#include "resident.hpp"

void bubbleSortByAge(Resident arr[], int size) {
    for (int i = 0; i < size - 1; i++) {
        for (int j = 0; j < size - i - 1; j++) {
            if (arr[j].age > arr[j + 1].age) {
                Resident temp = arr[j];
                arr[j]        = arr[j + 1];
                arr[j + 1]    = temp;
            }
        }
    }

    cout << "\nSorted by Age:\n";
    cout << left << setw(10) << "ID" << setw(10) << "Age" << endl;
    for (int i = 0; i < size; i++)
        cout << left << setw(10) << arr[i].residentID << setw(10) << arr[i].age << endl;

    size_t MemoryUsage = (sizeof(int) * 2) + sizeof(Resident);
    cout << "Extra memory for sorting: " << MemoryUsage << " bytes\n";
}

void bubbleSortByDistance(Resident arr[], int size) {
    for (int i = 0; i < size - 1; i++) {
        for (int j = 0; j < size - i - 1; j++) {
            if (arr[j].dailyDistance > arr[j + 1].dailyDistance) {
                Resident temp = arr[j];
                arr[j]        = arr[j + 1];
                arr[j + 1]    = temp;
            }
        }
    }

    cout << "\nSorted by Distance:\n";
    cout << left << setw(10) << "ID" << setw(10) << "Distance" << endl;
    for (int i = 0; i < size; i++)
        cout << left << setw(10) << arr[i].residentID << setw(10) << arr[i].dailyDistance << endl;

    size_t MemoryUsage = (sizeof(int) * 2) + sizeof(Resident);
    cout << "Extra memory for sorting: " << MemoryUsage << " bytes\n";
}

void bubbleSortByEmission(Resident arr[], int size) {
    for (int i = 0; i < size - 1; i++) {
        for (int j = 0; j < size - i - 1; j++) {
            if (arr[j].monthlyEmission > arr[j + 1].monthlyEmission) {
                Resident temp = arr[j];
                arr[j]        = arr[j + 1];
                arr[j + 1]    = temp;
            }
        }
    }

    cout << "\nSorted by Carbon Emission:\n";
    cout << left << setw(10) << "ID" << setw(15) << "Emission" << endl;
    for (int i = 0; i < size; i++)
        cout << left << setw(10) << arr[i].residentID << setw(15) << arr[i].monthlyEmission << endl;

    size_t MemoryUsage = (sizeof(int) * 2) + sizeof(Resident);
    cout << "Extra memory for sorting: " << MemoryUsage << " bytes\n";
}

void runSortExperiment(Resident cityA[], int sizeA,
                       Resident cityB[], int sizeB,
                       Resident cityC[], int sizeC) {
    cout << "\n===== SORTING EXPERIMENTS (ARRAY) =====\n";

    Resident masterList[MAX * 3];
    int totalCount = 0;

    for (int i = 0; i < sizeA; i++) masterList[totalCount++] = cityA[i];
    for (int i = 0; i < sizeB; i++) masterList[totalCount++] = cityB[i];
    for (int i = 0; i < sizeC; i++) masterList[totalCount++] = cityC[i];

    int sortChoice;
    cout << "1. Sort All by Age\n";
    cout << "2. Sort All by Distance\n";
    cout << "3. Sort All by Carbon Emission\n";
    cout << "Enter choice: ";
    cin >> sortChoice;

    cout << "Sorting " << totalCount << " combined records...\n";

    if (sortChoice == 1) bubbleSortByAge(masterList, totalCount);
    else if (sortChoice == 2) bubbleSortByDistance(masterList, totalCount);
    else if (sortChoice == 3) bubbleSortByEmission(masterList, totalCount);
    else cout << "Invalid choice.\n";

    cout << "\n[Note] Global analysis complete. Individual datasets remain unchanged.\n";
}
