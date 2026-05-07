#ifndef RESIDENT_HPP
#define RESIDENT_HPP

#include <iostream>
#include <fstream>
#include <sstream>
#include <iomanip>
#include <chrono>
#include <string>
using namespace std;

const int MAX = 200;

struct Resident {
    string residentID;
    int age;
    string transportMode;
    float dailyDistance;
    float emissionFactor;
    int averageDaysPerMonth;
    float monthlyEmission;
};

// data.cpp
float calculateMonthlyEmission(float distance, float factor, int days);
void loadFromFile(string filename, Resident city[], int &size);
void displayArray(Resident city[], int size);
float getTotalEmission(Resident city[], int size);

// cityAnalysis.cpp
void displayEmissionByTransport(Resident city[], int size);
void displayAgeGroupAnalysis(Resident city[], int size, string cityName);
void displayAgeGroupCarbonTable(Resident city[], int size, string cityName);
void runCityAnalysis(Resident cityA[], int sizeA, Resident cityB[], int sizeB, Resident cityC[], int sizeC);

// searchExperiment.cpp
void runAdvancedSearchArray(Resident cityA[], int sizeA, Resident cityB[], int sizeB, Resident cityC[], int sizeC);

// sortExperiment.cpp
void bubbleSortByAge(Resident arr[], int size);
void bubbleSortByDistance(Resident arr[], int size);
void bubbleSortByEmission(Resident arr[], int size);
void runSortExperiment(Resident cityA[], int sizeA, Resident cityB[], int sizeB, Resident cityC[], int sizeC);

// performanceAnalysis.cpp
void runPerformanceAnalysis(Resident cityA[], int sizeA, Resident cityB[], int sizeB, Resident cityC[], int sizeC);

// InsightsandRecommendation.cpp
void insightsAndRecommendations(Resident cityA[], int sizeA, Resident cityB[], int sizeB, Resident cityC[], int sizeC);

#endif
