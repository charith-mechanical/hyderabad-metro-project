#ifndef METRO_HPP
#define METRO_HPP

#include <bits/stdc++.h>
#include <cmath>
using namespace std;

// Constants
const int INF = 1e9;

const double MIN_SMARTCARD_BALANCE = 20.0;   // Rs. - minimum balance required to tap in
const int OVERSTAY_LIMIT_MINS      = 120;    // 2 hours inside paid area
const double OVERSTAY_PENALTY      = 30.0;   // Rs. flat penalty if exceeded
const int SAME_STATION_EXIT_MINS   = 5;      // if you exit same station after this, it's flagged
const double SAME_STATION_PENALTY  = 20.0;   // Rs. flat "no actual journey" penalty
const int TRANSFER_WALK_MINS       = 4;      // flat platform-to-platform walk penalty per line change
const int LINE_SNAG_DELAY_MINS     = 15;     // admin "technical snag" delay applied per affected line

const int OPERATING_OPEN_HOUR  = 6;   // 6:00 AM
const int OPERATING_CLOSE_HOUR = 23;  // 11:00 PM (last train; system treats >=23:00 as closed)

const int PEAK_MORNING_START = 7,  PEAK_MORNING_END = 10;  // 7am-10am
const int PEAK_EVENING_START = 17, PEAK_EVENING_END = 20;  // 5pm-8pm
const int PEAK_HEADWAY_MINS     = 4;
const int OFFPEAK_HEADWAY_MINS  = 8;

// NOTE on prices below: HMRL does not publish a flat everyday "tourist day
// pass" (only a holiday-only Super Saver Card valid on specific notified
// holidays, currently Rs.50 one-time + Rs.59 top-up, per L&T Metro's public
// announcement). The Tourist Pass and Student Pass prices/discounts here are
// SIMULATED for this project, not official HMRL figures, and are labeled as
// such wherever shown to the user.
const double TOURIST_PASS_PRICE   = 99.0;   // simulated flat-fee unlimited day pass
const double STUDENT_PASS_DISCOUNT = 0.30;  // simulated 30% off normal single fare
const double RETURN_TICKET_MULTIPLIER = 1.8; // simulated: cheaper than 2 singles, still a premium over 1

// ---------------------------------------------------------
// Console colors
// ---------------------------------------------------------
#define RED_COL "\033[31m"
#define GRN_COL "\033[32m"
#define YEL_COL "\033[33m"
#define BLU_COL "\033[34m"
#define MAG_COL "\033[35m"
#define RESET   "\033[0m"

// ---------------------------------------------------------
// Station amenities (Passenger Experience features)
// ---------------------------------------------------------
struct StationAmenities {
    bool has_parking      = false;
    bool has_elevator      = true;   // baseline assumption; flipped randomly per-session for realism
    bool elevator_working  = true;   // randomized "currently working" status
    bool has_escalator     = true;
    bool escalator_working = true;
    string multimodal_note = "";     // e.g. "Connecting to Indian Railways"
};

// ---------------------------------------------------------
// Smart Card wallet (Advanced Ticketing feature)
// ---------------------------------------------------------
struct ActiveJourney {
    bool in_progress  = false;
    int entry_station = -1;
    time_t entry_time = 0;
};

// ---------------------------------------------------------
// Ticket record (for Revenue Dashboard)
// ---------------------------------------------------------
struct TicketRecord {
    string src, dst;
    double fare;
    string ticket_type; // "Single", "Return", "Tourist Pass", "Student Pass"
};

// ---------------------------------------------------------
// Globals (defined in graph.cpp / various .cpp files)
// ---------------------------------------------------------
struct StationCoords {
    double lat, lon;
};

extern const int total_stations;
extern string stations[57];
extern StationCoords station_coordinates[57];
extern map<string, int> code;
extern double graph[57][57];
extern bool station_closed[57];
extern bool line_snag[3];            // index 0=RED,1=GREEN,2=BLUE -> technical snag delay active

extern map<int, double> mp;
extern vector<string> search_history;
extern int total_fare_collected;

extern map<string, double> smartcard_balances;     // card_id -> balance
extern map<string, ActiveJourney> active_journeys; // card_id -> current tap-in state
extern StationAmenities station_amenities[57];

extern vector<TicketRecord> ticket_log;            // for revenue dashboard
extern int tickets_sold_count;
extern map<string, int> route_popularity;          // "Src->Dst" -> count

// ---------------------------------------------------------
// graph.cpp
// ---------------------------------------------------------
void map_code();
string getLine(int id);
int getLineIndex(int id); // 0=RED,1=GREEN,2=BLUE, -1=unknown
double getActualDistance(vector<int>& path);
int countTransfers(vector<int>& path);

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

// ---------------------------------------------------------
// schedule.cpp (Time & Operational Realism)
// ---------------------------------------------------------
bool isMetroOpenNow(tm* ltm);
string nextTrainMessage(tm* ltm);
bool isPeakHour(tm* ltm);
int getHeadwayMins(tm* ltm);
int getTransferDelayMins(vector<int>& path);
int getLineSnagDelayMins(vector<int>& path);

// ---------------------------------------------------------
// wallet.cpp (Smart Card system)
// ---------------------------------------------------------
bool cardExists(const string& card_id);
void createOrRechargeCard(const string& card_id, double amount);
bool hasMinimumBalance(const string& card_id);
bool deductFare(const string& card_id, double amount);

// ---------------------------------------------------------
// journey.cpp (Tap-in / Tap-out / Overstay)
// ---------------------------------------------------------
bool tapIn(const string& card_id, int station_id);
struct TapOutResult {
    bool success = false;
    double distance_km = 0.0;
    double base_fare = 0.0;
    double penalty = 0.0;
    double total_charged = 0.0;
    int duration_mins = 0;
    bool overstay = false;
    bool same_station_flag = false;
    string message;
};
TapOutResult tapOut(const string& card_id, int exit_station_id);

// ---------------------------------------------------------
// amenities.cpp (Station Amenities Directory)
// ---------------------------------------------------------
void initAmenities();
void printAmenities(int station_id);

// ---------------------------------------------------------
// ticketing.cpp (Ticket types, PNR/QR)
// ---------------------------------------------------------
string generatePNR();
void printMockQR(const string& pnr);
double computeReturnFare(double one_way_fare);
double computeStudentFare(double base_fare);

#endif
