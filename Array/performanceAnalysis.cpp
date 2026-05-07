#include "resident.hpp"

void runPerformanceAnalysis(Resident cityA[], int sizeA,
                            Resident cityB[], int sizeB,
                            Resident cityC[], int sizeC) {
    cout << "\n========== PERFORMANCE ANALYSIS (ARRAY) ==========\n";
    cout << "Measures execution time and memory for sorting & searching\n";
    cout << "on the combined dataset (City A + B + C).\n";

    Resident masterPerf[MAX * 3];
    int totalPerf = 0;

    for (int i = 0; i < sizeA; i++) masterPerf[totalPerf++] = cityA[i];
    for (int i = 0; i < sizeB; i++) masterPerf[totalPerf++] = cityB[i];
    for (int i = 0; i < sizeC; i++) masterPerf[totalPerf++] = cityC[i];

    cout << "\nTotal records loaded: " << totalPerf << "\n";
    cout << string(60, '-') << "\n";

    Resident workCopy[MAX * 3];

    // ---- SORTING ----
    cout << "\n[SORTING EXPERIMENTS - Bubble Sort]\n";
    cout << left
         << setw(30) << "Sort Type"
         << setw(20) << "Time (microseconds)"
         << setw(20) << "Extra Memory (bytes)"
         << "Big-O\n";
    cout << string(80, '-') << "\n";

    // By Age
    for (int i = 0; i < totalPerf; i++) workCopy[i] = masterPerf[i];
    {
        auto tStart = chrono::high_resolution_clock::now();
        for (int i = 0; i < totalPerf - 1; i++)
            for (int j = 0; j < totalPerf - i - 1; j++)
                if (workCopy[j].age > workCopy[j + 1].age) {
                    Resident tmp = workCopy[j];
                    workCopy[j] = workCopy[j + 1];
                    workCopy[j + 1] = tmp;
                }
        auto tStop = chrono::high_resolution_clock::now();
        long long us = chrono::duration_cast<chrono::microseconds>(tStop - tStart).count();
        size_t mem   = (sizeof(int) * 2) + sizeof(Resident);
        cout << left << setw(30) << "By Age" << setw(20) << us << setw(20) << mem << "O(n^2)\n";
    }

    // By Daily Distance
    for (int i = 0; i < totalPerf; i++) workCopy[i] = masterPerf[i];
    {
        auto tStart = chrono::high_resolution_clock::now();
        for (int i = 0; i < totalPerf - 1; i++)
            for (int j = 0; j < totalPerf - i - 1; j++)
                if (workCopy[j].dailyDistance > workCopy[j + 1].dailyDistance) {
                    Resident tmp = workCopy[j];
                    workCopy[j] = workCopy[j + 1];
                    workCopy[j + 1] = tmp;
                }
        auto tStop = chrono::high_resolution_clock::now();
        long long us = chrono::duration_cast<chrono::microseconds>(tStop - tStart).count();
        size_t mem   = (sizeof(int) * 2) + sizeof(Resident);
        cout << left << setw(30) << "By Daily Distance" << setw(20) << us << setw(20) << mem << "O(n^2)\n";
    }

    // By Monthly Emission
    for (int i = 0; i < totalPerf; i++) workCopy[i] = masterPerf[i];
    {
        auto tStart = chrono::high_resolution_clock::now();
        for (int i = 0; i < totalPerf - 1; i++)
            for (int j = 0; j < totalPerf - i - 1; j++)
                if (workCopy[j].monthlyEmission > workCopy[j + 1].monthlyEmission) {
                    Resident tmp = workCopy[j];
                    workCopy[j] = workCopy[j + 1];
                    workCopy[j + 1] = tmp;
                }
        auto tStop = chrono::high_resolution_clock::now();
        long long us = chrono::duration_cast<chrono::microseconds>(tStop - tStart).count();
        size_t mem   = (sizeof(int) * 2) + sizeof(Resident);
        cout << left << setw(30) << "By Monthly Emission" << setw(20) << us << setw(20) << mem << "O(n^2)\n";
    }

    // ---- SEARCHING ----
    cout << "\n[SEARCHING EXPERIMENTS - Linear Search]\n";
    cout << left
         << setw(20) << "Target ID"
         << setw(12) << "Found?"
         << setw(20) << "Time (microseconds)"
         << setw(20) << "Memory (bytes)"
         << "Big-O\n";
    cout << string(80, '-') << "\n";

    string searchTargets[] = {
        "A001", "A100", "A200",
        "B001", "B089", "B178",
        "C001", "C061", "C122"
    };
    int numTargets = 9;
    double totalSearchTime = 0.0;

    for (int t = 0; t < numTargets; t++) {
        string target = searchTargets[t];
        int foundIdx = -1;

        auto sStart = chrono::high_resolution_clock::now();
        
        // Repeat search 1000 times to get measurable execution time
        for (int repeat = 0; repeat < 1000; repeat++) {
            for (int i = 0; i < totalPerf; i++) {
                if (masterPerf[i].residentID == target) {
                    foundIdx = i;
                    break;
                }
            }
        }
        
        auto sStop = chrono::high_resolution_clock::now();
        double us = chrono::duration<double, std::micro>(sStop - sStart).count() / 1000.0;
        totalSearchTime += us;

        size_t mem = sizeof(int) + sizeof(string) + sizeof(int);
        cout << left
             << setw(20) << target
             << setw(12) << (foundIdx >= 0 ? "Yes (idx " + to_string(foundIdx) + ")" : "Not found")
             << setw(20) << fixed << setprecision(2) << us
             << setw(20) << mem
             << "O(n)\n";
    }

    // ---- SUMMARY ----
    cout << "\n" << string(60, '=') << "\n";
    cout << "SUMMARY\n";
    cout << string(60, '=') << "\n";
    cout << left << setw(35) << "Total records analysed:" << totalPerf << "\n";
    cout << left << setw(35) << "Array block memory (bytes):" << sizeof(Resident) * totalPerf << "\n";
    cout << left << setw(35) << "Total search time (all targets):" << fixed << setprecision(2) << totalSearchTime << " us\n";
    cout << "\nArray characteristics:\n";
    cout << "  - Contiguous memory -> good cache performance\n";
    cout << "  - Bubble sort: O(n^2) time, O(1) extra space\n";
    cout << "  - Linear search: O(n) time, O(1) extra space\n";
    cout << "  - Random access by index: O(1)\n";
    cout << string(60, '=') << "\n";
}
