#include "metro.hpp"

int main() {
    map_code(); // Initialize the network from graph.cpp

    while(true) {
        cout << "\n=========================================\n";
        cout << "      HYDERABAD METRO ROUTING SYSTEM       \n";
        cout << "=========================================\n";
        cout << "1. View list of Stations\n";
        cout << "2. Get route & Ticket (A to B)\n";
        cout << "3. Get route VIA a station (A to B via C)\n";
        cout << "4. View Search History\n";
        cout << "5. View Fare Summary\n";
        cout << "6. Export Search History to file\n";
        cout << "7. Exit System\n";
        cout << "-----------------------------------------\n";

        int choice;
        cout << "Enter your choice: ";
        cin >> choice;

        // Handle invalid inputs or EOF to prevent infinite loops
        if (cin.fail()) {
            cout << RED_COL << "\n[!] Input stream ended or invalid. Shutting down.\n" << RESET;
            break;
        }

        if(choice == 0) {
            string pass;
            cout << RED_COL << "\n[ADMIN MODE] Enter Password: " << RESET;
            cin >> pass;
            if (cin.fail()) { cout << RED_COL << "\n[!] Input stream ended.\n" << RESET; break; }
            if(pass == "admin123") {
                cout << "\n1. Close a Station (Simulate Disruption)\n";
                cout << "2. Reopen a Single Station\n";
                cout << "3. Reset Network to Normal\n";
                int act; cin >> act;
                if (cin.fail()) { cout << RED_COL << "\n[!] Input stream ended.\n" << RESET; break; }
                if(act == 1) {
                    string st; cout << "Enter station to close: "; cin >> st;
                    if(validateStation(st)) {
                        int id = code[st];
                        station_closed[id] = true;
                        cout << RED_COL << "[!] " << st << " is now CLOSED. Future routes will bypass it." << RESET << "\n";
                    }
                } else if(act == 2) {
                    // Reopen a specific station while preserving other closures
                    string st; cout << "Enter station to reopen: "; cin >> st;
                    if(validateStation(st)) {
                        int id = code[st];
                        if (!station_closed[id]) {
                            cout << YEL_COL << "[i] " << st << " was not closed.\n" << RESET;
                        } else {
                            station_closed[id] = false;
                            cout << GRN_COL << "[!] " << st << " is now OPEN again." << RESET << "\n";
                        }
                    }
                } else if(act == 3) {
                    map_code();
                    cout << GRN_COL << "[!] Network Reset. All stations open." << RESET << "\n";
                }
            } else cout << RED_COL << "Access Denied.\n" << RESET;
            continue;
        }

        if(choice == 1) {
            cout << "\n";
            for(int i = 0; i < total_stations; i += 3) {
                string label0 = stations[i] + (station_closed[i] ? " [CLOSED]" : "");
                cout << i+1 << ". " << left << setw(28) << label0;
                if(i+1 < total_stations) {
                    string label1 = stations[i+1] + (station_closed[i+1] ? " [CLOSED]" : "");
                    cout << i+2 << ". " << left << setw(28) << label1;
                }
                if(i+2 < total_stations) {
                    string label2 = stations[i+2] + (station_closed[i+2] ? " [CLOSED]" : "");
                    cout << i+3 << ". " << label2;
                }
                cout << "\n";
            }
        }
        else if(choice == 2) {
            string ssrc, sdst;
            cout << "\nEnter Source Station: "; cin >> ssrc;
            cout << "Enter Destination Station: "; cin >> sdst;

            if (!validateStation(ssrc) || !validateStation(sdst)) continue;

            if (station_closed[code[ssrc]] || station_closed[code[sdst]]) {
                cout << RED_COL << "\n[!] One of the chosen stations is currently CLOSED for disruption.\n" << RESET;
                continue;
            }

            cout << "\nRouting Preference:\n1. Fastest Route\n2. Fewest Transfers\nChoice: ";
            int pref; cin >> pref;
            bool avoid_transfers = (pref == 2);

            int src = code[ssrc], dst = code[sdst];
            vector<int> route = dijk(src, avoid_transfers);

            if (mp[dst] >= INF/2) {
                cout << RED_COL << "\n[!] ROUTE NOT POSSIBLE. The destination is unreachable.\n" << RESET;
                continue;
            }

            stack<int> st;
            int ptr = dst;
            while(ptr >= 0 && ptr < total_stations && ptr != route[ptr]) {
                st.push(ptr); ptr = route[ptr];
            }
            st.push(src);

            vector<int> path;
            while(!st.empty()) { path.push_back(st.top()); st.pop(); }

            double dist = getActualDistance(path);
            int stops = path.size() - 1;
            int eta_mins = (int)getETA(dist, stops);

            cout << fixed << setprecision(2);
            cout << "\n** Total Distance: " << dist << " km (" << stops << " stops) **\n";
            cout << "** Current Time  : " << getCurrentTime() << " **\n";
            cout << "** Est. Arrival  : " << getArrivalTime(eta_mins) << " (~" << eta_mins << " mins) **\n";
            cout << "** Ticket Fare   : Rs. " << getFare(dist) << " **\n";

            printRoute(path);
            search_history.push_back(ssrc + " -> " + sdst + " (" + to_string(dist).substr(0,4) + " km)");

            cout << "Would you like to print a ticket? (y/n): ";
            char t; cin >> t;
            if(t == 'y' || t == 'Y') generateTicket(ssrc, sdst, dist, stops, eta_mins, path);
        }
        else if(choice == 3) {
            // VIA ROUTE LOGIC (Combined)
            string ssrc, svia, sdst;
            cout << "\nEnter Source: "; cin >> ssrc;
            cout << "Enter VIA: "; cin >> svia;
            cout << "Enter Destination: "; cin >> sdst;

            if (!validateStation(ssrc) || !validateStation(svia) || !validateStation(sdst)) continue;

            if (station_closed[code[ssrc]] || station_closed[code[svia]] || station_closed[code[sdst]]) {
                cout << RED_COL << "\n[!] One of the chosen stations is currently CLOSED for disruption.\n" << RESET;
                continue;
            }

            int src = code[ssrc], via_node = code[svia], dst = code[sdst];

            vector<int> route1 = dijk(src, false);
            if (mp[via_node] >= INF/2) {
                cout << RED_COL << "\n[!] ROUTE NOT POSSIBLE via that station.\n" << RESET;
                continue;
            }
            stack<int> st1; int ptr1 = via_node;
            while(ptr1 >= 0 && ptr1 < total_stations && ptr1 != route1[ptr1]) { st1.push(ptr1); ptr1 = route1[ptr1]; }
            st1.push(src);

            vector<int> route2 = dijk(via_node, false);
            if (mp[dst] >= INF/2) {
                cout << RED_COL << "\n[!] ROUTE NOT POSSIBLE from that VIA station to destination.\n" << RESET;
                continue;
            }
            stack<int> st2; int ptr2 = dst;
            while(ptr2 >= 0 && ptr2 < total_stations && ptr2 != route2[ptr2]) { st2.push(ptr2); ptr2 = route2[ptr2]; }
            st2.push(via_node);

            vector<int> full_path;
            while(!st1.empty()) { full_path.push_back(st1.top()); st1.pop(); }
            st2.pop();
            while(!st2.empty()) { full_path.push_back(st2.top()); st2.pop(); }

            double totalDist = getActualDistance(full_path);
            int totalStops = full_path.size() - 1;
            int eta_mins = (int)getETA(totalDist, totalStops);

            cout << fixed << setprecision(2);
            cout << "\n** Total Distance: " << totalDist << " km (" << totalStops << " stops) **\n";
            cout << "** Est. Arrival  : " << getArrivalTime(eta_mins) << " **\n";
            cout << "** Ticket Fare   : Rs. " << getFare(totalDist) << " **\n";
            printRoute(full_path);
            search_history.push_back(ssrc + " -> " + svia + " -> " + sdst + " (" + to_string(totalDist).substr(0,4) + " km)");
        }
        else if(choice == 4) {
            cout << "\n--- RECENT SEARCHES ---\n";
            if(search_history.empty()) cout << "No recent searches.\n";
            else for(size_t i = 0; i < search_history.size(); i++) cout << i+1 << ". " << search_history[i] << "\n";
        }
        else if(choice == 5) {
            // Display session fare summary
            cout << "\n--- FARE SUMMARY (this session) ---\n";
            cout << "Total fare collected: Rs. " << total_fare_collected << "\n";
        }
        else if(choice == 6) {
            // Persist search history to a file
            ofstream hist("search_history.txt");
            if (!hist) {
                cout << RED_COL << "[!] Could not write search_history.txt\n" << RESET;
            } else {
                hist << "HYDERABAD METRO - SEARCH HISTORY EXPORT\n";
                hist << "========================================\n";
                if (search_history.empty()) {
                    hist << "No searches recorded this session.\n";
                } else {
                    for (size_t i = 0; i < search_history.size(); i++)
                        hist << i+1 << ". " << search_history[i] << "\n";
                }
                hist.close();
                cout << YEL_COL << "[SUCCESS] History exported to 'search_history.txt'!" << RESET << "\n";
            }
        }
        else if (choice == 7) {
            cout << MAG_COL << "\n** System Offline. Goodbye! **\n" << RESET;
            break;
        }
    }
    return 0;
}