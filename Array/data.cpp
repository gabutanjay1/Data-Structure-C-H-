#include "resident.hpp"

float calculateMonthlyEmission(float distance, float factor, int days) {
    return distance * factor * days;
}

void loadFromFile(string filename, Resident city[], int &size) {
    ifstream infile(filename);
    string line, temp;

    if (!infile) {
        cout << "Error opening file: " << filename << endl;
        size = 0;
        return;
    }

    size = 0;
    getline(infile, line);

    while (getline(infile, line) && size < MAX) {
        stringstream ss(line);

        getline(ss, city[size].residentID, ',');

        getline(ss, temp, ',');
        city[size].age = stoi(temp);

        getline(ss, city[size].transportMode, ',');

        getline(ss, temp, ',');
        city[size].dailyDistance = stof(temp);

        getline(ss, temp, ',');
        city[size].emissionFactor = stof(temp);

        getline(ss, temp, ',');
        city[size].averageDaysPerMonth = stoi(temp);

        city[size].monthlyEmission = calculateMonthlyEmission(
            city[size].dailyDistance,
            city[size].emissionFactor,
            city[size].averageDaysPerMonth
        );

        size++;
    }
    infile.close();
}

void displayArray(Resident city[], int size) {
    cout << left
         << setw(10) << "ID"
         << setw(5)  << "Age"
         << setw(15) << "Transport"
         << setw(10) << "Distance"
         << setw(10) << "Emission"
         << endl;

    for (int i = 0; i < size; i++) {
        cout << left
             << setw(10) << city[i].residentID
             << setw(5)  << city[i].age
             << setw(15) << city[i].transportMode
             << setw(10) << city[i].dailyDistance
             << setw(10) << city[i].monthlyEmission
             << endl;
    }
}

float getTotalEmission(Resident city[], int size) {
    float total = 0;
    for (int i = 0; i < size; i++)
        total += city[i].monthlyEmission;
    return total;
}
