#include "metro.hpp"

// Initializes per-station amenity data. Parking is set for known major/
// terminal/interchange stations (a reasonable approximation - HMRL provides
// paid parking at major stations like Miyapur, LB Nagar, Ameerpet, Nagole,
// and Parade Ground). Elevator/escalator "currently working" status is
// randomized each session to simulate real-world intermittent breakdowns;
// this is explicitly a simulation, not a live feed of real equipment status.
void initAmenities() {
    static bool seeded = false;
    if (!seeded) {
        srand((unsigned)time(0));
        seeded = true;
    }

    for (int i = 0; i < total_stations; i++) {
        StationAmenities a;
        a.has_elevator = true;
        a.has_escalator = true;
        // ~92% chance equipment is working at any given moment - breakdowns
        // are the exception, not the norm, in a real metro system.
        a.elevator_working  = (rand() % 100) < 92;
        a.escalator_working = (rand() % 100) < 92;
        station_amenities[i] = a;
    }

    // Known major/terminal/interchange stations with parking.
    vector<string> parking_stations = {
        "Miyapur", "LB_Nagar", "Ameerpet", "Nagole", "Parade_Ground",
        "Raidurg", "JBS_Parade_Ground", "Uppal", "HITEC_City"
    };
    for (auto& name : parking_stations) {
        if (code.count(name)) station_amenities[code[name]].has_parking = true;
    }

    // Multi-modal connection notes for specific stations.
    if (code.count("Secunderabad_East"))
        station_amenities[code["Secunderabad_East"]].multimodal_note = "Connecting to Indian Railways (Secunderabad Junction)";
    if (code.count("Nampally"))
        station_amenities[code["Nampally"]].multimodal_note = "Connecting to Indian Railways (Hyderabad Deccan)";
    if (code.count("Malakpet"))
        station_amenities[code["Malakpet"]].multimodal_note = "Connecting to Indian Railways (Malakpet Station)";
    if (code.count("Raidurg"))
        station_amenities[code["Raidurg"]].multimodal_note = "Connecting to Airport Shuttle Buses (RGIA via Pushpak)";
    if (code.count("JBS_Parade_Ground"))
        station_amenities[code["JBS_Parade_Ground"]].multimodal_note = "Connecting to JBS (Jubilee Bus Station) - TSRTC long-distance buses";
    if (code.count("MGBS"))
        station_amenities[code["MGBS"]].multimodal_note = "Connecting to MGBS (Mahatma Gandhi Bus Station) - TSRTC city & district buses";
}

void printAmenities(int station_id) {
    if (station_id < 0 || station_id >= total_stations) return;
    StationAmenities& a = station_amenities[station_id];

    cout << "\n--- AMENITIES: " << stations[station_id] << " (" << getLine(station_id) << ") ---\n";
    cout << "Parking Available : " << (a.has_parking ? (GRN_COL + string("Yes") + RESET) : (RED_COL + string("No") + RESET)) << "\n";

    cout << "Elevator           : ";
    if (!a.has_elevator) cout << "N/A\n";
    else cout << (a.elevator_working ? (GRN_COL + string("Working") + RESET) : (RED_COL + string("OUT OF SERVICE") + RESET)) << "\n";

    cout << "Escalator          : ";
    if (!a.has_escalator) cout << "N/A\n";
    else cout << (a.escalator_working ? (GRN_COL + string("Working") + RESET) : (RED_COL + string("OUT OF SERVICE") + RESET)) << "\n";

    if (!a.multimodal_note.empty()) {
        cout << YEL_COL << "Multi-Modal Link   : " << a.multimodal_note << RESET << "\n";
    }
    cout << "\n";
}
