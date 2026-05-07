#include "residence.hpp"

void sortLinkedList(Residence* head, int criteria) {
    if (head == NULL || head->next == NULL) return;

    auto start = high_resolution_clock::now();

    bool swapped;
    Residence* ptr1;
    Residence* lptr = NULL;

    do {
        swapped = false;
        ptr1    = head;

        while (ptr1->next != lptr) {
            bool condition = false;

            if (criteria == 1) condition = stoi(ptr1->Age) > stoi(ptr1->next->Age);
            else if (criteria == 2) condition = stod(ptr1->DailyDistance) > stod(ptr1->next->DailyDistance);
            else if (criteria == 3) condition = stod(ptr1->CarbonEmission)> stod(ptr1->next->CarbonEmission);

            if (condition) {
                swap(ptr1->ResidentID, ptr1->next->ResidentID);
                swap(ptr1->Age, ptr1->next->Age);
                swap(ptr1->ModeofTransport, ptr1->next->ModeofTransport);
                swap(ptr1->DailyDistance, ptr1->next->DailyDistance);
                swap(ptr1->CarbonEmission, ptr1->next->CarbonEmission);
                swap(ptr1->AvgDayperMonth, ptr1->next->AvgDayperMonth);
                swap(ptr1->monthlyEmission, ptr1->next->monthlyEmission);
                swapped = true;
            }
            ptr1 = ptr1->next;
        }
        lptr = ptr1;
    } while (swapped);

    auto stop     = high_resolution_clock::now();
    auto duration = duration_cast<microseconds>(stop - start);

    cout << " ----- SORTING PERFORMANCE -----\n";
    cout << "Execution Time : " << duration.count() << " microseconds\n";

    size_t MemoryUsage = sizeof(swapped) + sizeof(ptr1) + sizeof(lptr)
                       + sizeof(start)   + sizeof(stop)  + sizeof(duration);
    cout << "Memory Usage for Sorting: " << MemoryUsage << " bytes\n";
    cout << "--------------------------------\n" << endl;
}

void runSortExperiment(Residence* headA, Residence*& tailA,
                       Residence* headB, Residence*& tailB,
                       Residence* headC, Residence*& tailC) {
    cout << "\n===== SORTING EXPERIMENT (LINKED LIST) =====\n";

    if (headA == NULL || headB == NULL || headC == NULL) {
        cout << "Error: Datasets are empty. Load data first.\n";
        return;
    }

    tailA->next = headB;
    tailB->next = headC;
    tailC->next = NULL;

    int sortChoice;
    cout << "1. Sort All by Age\n";
    cout << "2. Sort All by Distance\n";
    cout << "3. Sort All by Carbon Emission\n";
    cout << "Enter choice: ";
    cin >> sortChoice;

    cout << "Sorting combined datasets...\n";
    sortLinkedList(headA, sortChoice);

    cout << "Press Enter to view the full sorted list...";
    cin.ignore();
    cin.get();

    cout << "\n--- GLOBAL SORTED RESULTS ---\n";
    displaylist(headA);

    tailA->next = NULL;
    tailB->next = NULL;
    tailC->next = NULL;

    cout << "\n[System] Datasets successfully un-linked. Other menus will work normally now.\n";
}
