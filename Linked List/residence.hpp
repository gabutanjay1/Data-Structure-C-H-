#ifndef RESIDENCE_HPP
#define RESIDENCE_HPP

#include <iostream>
#include <fstream>
#include <sstream>
#include <iomanip>
#include <chrono>
#include <string>

using namespace std::chrono;
using namespace std;

struct Residence {
    string ResidentID;
    string Age;
    string ModeofTransport;
    string DailyDistance;
    string CarbonEmission;
    string AvgDayperMonth;
    double monthlyEmission;
    Residence* next;
};

// data.cpp
void appendtoLinkedList(Residence*& head, Residence*& tail, string ResidentID, string Age, string ModeofTransport, string DailyDistance, string CarbonEmission, string AvgDayperMonth, double monthlyEmission);
void processFile(string filename, Residence*& head, Residence*& tail);
void displaylist(Residence* head);
double calculateNodeEmission(Residence* node);
double getTotalEmissionLinkedList(Residence* head);

// cityAnalysis.cpp
void groupAnalysis(Residence* head, int minAge);
void runAllGroups(Residence* head, string cityName);
void groupAnalysisCombined(Residence* hA, Residence* hB, Residence* hC, int minAge);
void displayEmissionByTransportLinkedList(Residence* head, string cityName);
string getAgeGroupName(int minAge);
void displayAgeGroupCarbonTable(Residence* head, int minAge);
void runCarbonAgeGroupReport(Residence* head, string cityName);
void runCityAnalysis(Residence* headA, Residence* headB, Residence* headC);

// searchExperiment.cpp
void runSearchExperiment(Residence* headA, Residence* headB, Residence* headC);

// sortExperiment.cpp
void sortLinkedList(Residence* head, int criteria);
void runSortExperiment(Residence* headA, Residence*& tailA, Residence* headB, Residence*& tailB, Residence* headC, Residence*& tailC);

// performanceAnalysis.cpp
void runPerformanceAnalysis(Residence* headA, Residence* headB, Residence* headC);

// InsightsandRecommendation.cpp
void insightsAndRecommendations(Residence* headA, Residence* headB, Residence* headC);

#endif
