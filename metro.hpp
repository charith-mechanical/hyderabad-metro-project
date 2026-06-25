#ifndef METRO_HPP
#define METRO_HPP
#include<iostream>
#include <bits/stdc++.h>
using namespace std;

// Constants
const int INF = 1e9;

// Console colors
#define RED_COL "\033[31m"
#define GRN_COL "\033[32m"
#define YEL_COL "\033[33m"
#define BLU_COL "\033[34m"
#define MAG_COL "\033[35m"
#define RESET   "\033[0m"

// Globals (defined in graph.cpp / routing.cpp)
extern const int total_stations;
extern string stations[57];
extern map<string, int> code;
extern double graph[57][57];
extern bool station_closed[57];          // Tracks per-station operational status (open/closed)

extern map<int, double> mp;
extern vector<string> search_history;
extern int total_fare_collected;         // Tracks total fare collected across the current session

// ---------------------------------------------------------
// graph.cpp
// ---------------------------------------------------------
void map_code();
string getLine(int id);
double getActualDistance(vector<int>& path);

// ---------------------------------------------------------
// distances.cpp
// ---------------------------------------------------------
void addEdge(int u, int v, double dist_km);
void loadDistances();

// ---------------------------------------------------------
// routing.cpp
// ---------------------------------------------------------
vector<int> dijk(int src, bool avoid_transfers);

// ---------------------------------------------------------
// utils.cpp
// ---------------------------------------------------------
string getCurrentTime();
string getArrivalTime(int travel_time_mins);
double getETA(double distance_km, int stops);
int getFare(double distance_km);
int levenshteinDist(string word1, string word2);
bool validateStation(string& stationName);
void printRoute(vector<int> path);
void generateTicket(string src, string dst, double distance, int stops, int eta_mins, vector<int> path);
#endif