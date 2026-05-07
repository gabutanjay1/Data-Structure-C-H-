#include "residence.hpp"

// Deep-copy a linked list; returns {head, tail} of the copy
static pair<Residence*, Residence*> deepCopy(Residence* src) {
    Residence* cHead = NULL;
    Residence* cTail = NULL;
    while (src) {
        Residence* n = new Residence();
        *n = *src;
        n->next = NULL;
        if (!cHead) { cHead = cTail = n; }
        else { cTail->next = n; cTail = n; }
        src = src->next;
    }
    return {cHead, cTail};
}

// Free a linked list
static void freeList(Residence* h) {
    while (h) { Residence* t = h; h = h->next; delete t; }
}

// Bubble-sort a list by criteria; returns time taken in microseconds
static long long timedSort(Residence* head, int criteria) {
    if (!head || !head->next) return 0LL;

    auto tStart = high_resolution_clock::now();

    bool swapped;
    Residence* lptr = NULL;
    do {
        swapped = false;
        Residence* ptr1 = head;
        while (ptr1->next != lptr) {
            bool cond = false;
            if (criteria == 1) cond = stoi(ptr1->Age) > stoi(ptr1->next->Age);
            else if (criteria == 2) cond = stod(ptr1->DailyDistance)  > stod(ptr1->next->DailyDistance);
            else if (criteria == 3) cond = stod(ptr1->CarbonEmission) > stod(ptr1->next->CarbonEmission);
            if (cond) {
                swap(ptr1->ResidentID, ptr1->next->ResidentID);
                swap(ptr1->Age, ptr1->next->Age);
                swap(ptr1->ModeofTransport, ptr1->next->ModeofTransport);
                swap(ptr1->DailyDistance, ptr1->next->DailyDistance);
                swap(ptr1->CarbonEmission, ptr1->next->CarbonEmission);
                swap(ptr1->AvgDayperMonth, ptr1->next->AvgDayperMonth);
                swapped = true;
            }

            ptr1 = ptr1->next;
        }

        lptr = ptr1;

    } while (swapped);

    auto tStop = high_resolution_clock::now();
    return duration_cast<microseconds>(tStop - tStart).count();
}

void runPerformanceAnalysis(Residence* headA, Residence* headB, Residence* headC) {
    cout << "\n========== PERFORMANCE ANALYSIS (LINKED LIST) ==========\n";
    cout << "Measures execution time and memory for sorting & searching\n";
    cout << "on the combined dataset (City A + B + C).\n";

    // Count total nodes
    int totalNodes   = 0;
    Residence* counter = headA;
    while (counter) { totalNodes++; counter = counter->next; }
    counter = headB;
    while (counter) { totalNodes++; counter = counter->next; }
    counter = headC;
    while (counter) { totalNodes++; counter = counter->next; }

    cout << "\nTotal records loaded: " << totalNodes << "\n";
    cout << string(60, '-') << "\n";

    // ---- SORTING ----
    cout << "\n[SORTING EXPERIMENTS - Bubble Sort]\n";
    cout << left
         << setw(30) << "Sort Type"
         << setw(20) << "Time (microseconds)"
         << setw(20) << "Extra Memory (bytes)"
         << "Big-O\n";
    cout << string(80, '-') << "\n";

    size_t sortMem = sizeof(bool) + sizeof(Residence*) * 2
                   + sizeof(high_resolution_clock::time_point) * 2;

    string sortLabels[] = {"By Age", "By Daily Distance", "By Carbon Emission Factor"};

    for (int criteria = 1; criteria <= 3; criteria++) {
        pair<Residence*, Residence*> copyA = deepCopy(headA);
        pair<Residence*, Residence*> copyB = deepCopy(headB);
        pair<Residence*, Residence*> copyC = deepCopy(headC);

        if (copyA.second) copyA.second->next = copyB.first;
        if (copyB.second) copyB.second->next = copyC.first;

        Residence* mergedHead = copyA.first ? copyA.first
                              : (copyB.first ? copyB.first : copyC.first);

        long long us = timedSort(mergedHead, criteria);

        cout << left
             << setw(30) << sortLabels[criteria - 1]
             << setw(20) << us
             << setw(20) << sortMem
             << "O(n^2)\n";

        freeList(mergedHead);
    }

    // ---- SEARCHING ----
    cout << "\n[SEARCHING EXPERIMENTS - Linear Search by Resident ID]\n";
    cout << left
         << setw(20) << "Target ID"
         << setw(12) << "Found?"
         << setw(20) << "Time (microseconds)"
         << setw(20) << "Memory (bytes)"
         << "Big-O\n";
    cout << string(80, '-') << "\n";

    pair<Residence*, Residence*> searchA = deepCopy(headA);
    pair<Residence*, Residence*> searchB = deepCopy(headB);
    pair<Residence*, Residence*> searchC = deepCopy(headC);

    if (searchA.second) searchA.second->next = searchB.first;
    if (searchB.second) searchB.second->next = searchC.first;

    Residence* searchHead = searchA.first ? searchA.first
                          : (searchB.first ? searchB.first : searchC.first);

    string targets[]  = {"A001", "A100", "A200", "B001", "B089", "B178", "C001", "C061", "C122"};
    int numTargets    = 9;
    size_t searchMem  = sizeof(Residence*) + sizeof(string) + sizeof(bool);
    double totalSearchTime = 0.0;

    for (int t = 0; t < numTargets; t++) {
        string target = targets[t];
        bool found    = false;

        auto sStart = high_resolution_clock::now();
        
        // Repeat search 1000 times to get measurable execution time
        for (int repeat = 0; repeat < 1000; repeat++) {
            Residence* cur = searchHead;
            while (cur) {
                if (cur->ResidentID == target) { found = true; break; }
                cur = cur->next;
            }
        }
        
        auto sStop = high_resolution_clock::now();
        double us = duration<double, std::micro>(sStop - sStart).count() / 1000.0; // Average per search
        totalSearchTime += us;

        cout << left
             << setw(20) << target
             << setw(12) << (found ? "Yes" : "Not found")
             << setw(20) << fixed << setprecision(2) << us
             << setw(20) << searchMem
             << "O(n)\n";
    }

    freeList(searchHead);

    // ---- SUMMARY ----
    cout << "\n" << string(60, '=') << "\n";
    cout << "SUMMARY\n";
    cout << string(60, '=') << "\n";
    cout << left << setw(38) << "Total records analysed:" << totalNodes << "\n";
    cout << left << setw(38) << "Node memory estimate (bytes):" << sizeof(Residence) * totalNodes << "\n";
    cout << left << setw(38) << "Total search time (all targets):" << fixed << setprecision(2) << totalSearchTime << " us\n";
    cout << "\nLinked List characteristics:\n";
    cout << "  - Non-contiguous memory -> pointer overhead per node\n";
    cout << "  - Bubble sort: O(n^2) time, O(1) extra space\n";
    cout << "  - Linear search: O(n) time, O(1) extra space\n";
    cout << "  - No random access by index: O(n) to reach position\n";
    cout << string(60, '=') << "\n";
}
