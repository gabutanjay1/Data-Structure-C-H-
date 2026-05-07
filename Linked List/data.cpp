#include "residence.hpp"

void appendtoLinkedList(Residence*& head, Residence*& tail, string ResidentID, string Age, string ModeofTransport, string DailyDistance, string CarbonEmission, string AvgDayperMonth, double monthlyEmission) {
    Residence* newNode = new Residence();
    newNode->ResidentID = ResidentID;
    newNode->Age = Age;
    newNode->ModeofTransport = ModeofTransport;
    newNode->DailyDistance = DailyDistance;
    newNode->CarbonEmission = CarbonEmission;
    newNode->AvgDayperMonth = AvgDayperMonth;
    newNode->monthlyEmission = monthlyEmission;
    newNode->next = NULL;

    if (head == NULL) {
        head = newNode;
        tail = newNode;
    } else {
        tail->next = newNode;
        tail = newNode;
    }
}

void processFile(string filename, Residence*& head, Residence*& tail) {
    ifstream file(filename);
    string line;

    if (!file.is_open()) return;

    getline(file, line);

    while (getline(file, line)) {
        stringstream ss(line);
        string ResidentID, Age, ModeofTransport, DailyDistance, CarbonEmission, AvgDayperMonth;

        if (getline(ss, ResidentID, ',') &&
            getline(ss, Age, ',') &&
            getline(ss, ModeofTransport, ',') &&
            getline(ss, DailyDistance, ',') &&
            getline(ss, CarbonEmission, ',') &&
            getline(ss, AvgDayperMonth, ',')) {

            double dist = stod(DailyDistance);
            double factor = stod(CarbonEmission);
            int days = stoi(AvgDayperMonth);
            double monthlyEmission = dist * factor * days;

            appendtoLinkedList(head, tail, ResidentID, Age, ModeofTransport,
                               DailyDistance, CarbonEmission, AvgDayperMonth, monthlyEmission);
        }
    }
    file.close();
}

void displaylist(Residence* head) {
    Residence* current = head;
    cout << "ResidentID | Age | Mode of Transport | Daily Distance | Carbon Emission | Average Days per Month" << endl;
    cout << "------------------------------------------------------------------------------------------------" << endl;

    while (current != NULL) {
        cout << current->ResidentID << " | " << current->Age << " | "
             << current->ModeofTransport << " | " << current->DailyDistance << " | "
             << current->CarbonEmission  << " | " << current->AvgDayperMonth << endl;
        current = current->next;
    }
}

double calculateNodeEmission(Residence* node) {
    double dist = stof(node->DailyDistance);
    double factor = stof(node->CarbonEmission);
    int days = stoi(node->AvgDayperMonth);
    return dist * factor * days;
}

double getTotalEmissionLinkedList(Residence* head) {
    double total = 0;
    Residence* current = head;

    while (current != NULL) {
        total += calculateNodeEmission(current);
        current = current->next;
    }

    return total;
}
