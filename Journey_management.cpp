#include "metro.hpp"

// Tap-in: checks balance, checks the card isn't already mid-journey,
// records entry station + timestamp.
bool tapIn(const string& card_id, int station_id) {
    if (!cardExists(card_id)) return false;
    if (!hasMinimumBalance(card_id)) return false;
    if (active_journeys[card_id].in_progress) return false; // already tapped in somewhere
    if (station_closed[station_id]) return false;

    ActiveJourney j;
    j.in_progress = true;
    j.entry_station = station_id;
    j.entry_time = time(0);
    active_journeys[card_id] = j;
    return true;
}

// Tap-out: computes the shortest-path distance from the recorded entry
// station to the exit station, derives the fare, applies overstay / same-
// station penalties based on elapsed real time, deducts everything from
// the card, and clears the active journey so the card can be used again.
TapOutResult tapOut(const string& card_id, int exit_station_id) {
    TapOutResult result;

    if (!cardExists(card_id) || !active_journeys[card_id].in_progress) {
        result.message = "No active journey found for this card. Did you tap in first?";
        return result;
    }

    ActiveJourney& j = active_journeys[card_id];
    time_t now = time(0);
    int duration_mins = (int)((now - j.entry_time) / 60);
    result.duration_mins = duration_mins;

    int entry_station = j.entry_station;

    // Same-station check: entered and exiting the same station.
    // Treated as a real (flagged) round-trip only if some minimum dwell
    // time has passed; an immediate re-exit at 0 minutes is just a
    // cancelled tap and shouldn't be penalized.
    if (entry_station == exit_station_id && duration_mins >= SAME_STATION_EXIT_MINS) {
        result.same_station_flag = true;
        result.distance_km = 0.0;
        result.base_fare = getFare(0.0);
        result.penalty = SAME_STATION_PENALTY;
    } else {
        vector<int> via = dijk(entry_station, false);
        if (mp[exit_station_id] >= INF/2) {
            result.message = "Exit station is unreachable from entry station (network disruption?). Journey not closed - see admin.";
            return result;
        }
        vector<int> path;
        int ptr = exit_station_id;
        while (ptr >= 0 && ptr < total_stations && ptr != via[ptr]) {
            path.push_back(ptr);
            ptr = via[ptr];
        }
        path.push_back(entry_station);
        reverse(path.begin(), path.end());

        result.distance_km = getActualDistance(path);
        result.base_fare = getFare(result.distance_km);

        if (duration_mins > OVERSTAY_LIMIT_MINS) {
            result.overstay = true;
            result.penalty += OVERSTAY_PENALTY;
        }
    }

    result.total_charged = result.base_fare + result.penalty;

    if (!deductFare(card_id, result.total_charged)) {
        result.message = "Insufficient balance to cover fare + penalty. Please recharge before exiting.";
        return result;
    }

    // Journey closed successfully; clear the active-journey state.
    j.in_progress = false;
    j.entry_station = -1;

    result.success = true;
    if (result.same_station_flag) {
        result.message = "Same-station exit after " + to_string(duration_mins) +
                          " min - charged minimum fare + no-journey penalty.";
    } else if (result.overstay) {
        result.message = "Overstay detected (" + to_string(duration_mins) +
                          " min in paid area) - overstay penalty applied.";
    } else {
        result.message = "Journey closed normally.";
    }
    return result;
}
