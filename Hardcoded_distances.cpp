#include "metro.hpp"

// Utility to add undirected edges
void addEdge(int u, int v, double dist_km) {
    graph[u][v] = dist_km;
    graph[v][u] = dist_km;
}

void loadDistances() {
    // ---------------------------------------------------------
    // RED LINE DISTANCES (IDs 0 to 26)
    // Total: ~29.4 km (official line length: 29.21 km)
    // ---------------------------------------------------------
    addEdge(0, 1, 1.8);  // Miyapur -> JNTU College
    addEdge(1, 2, 1.5);  // JNTU College -> KPHB Colony
    addEdge(2, 3, 1.3);  // KPHB Colony -> Kukatpally
    addEdge(3, 4, 1.5);  // Kukatpally -> Balanagar
    addEdge(4, 5, 0.9);  // Balanagar -> Moosapet
    addEdge(5, 6, 1.0);  // Moosapet -> Bharat Nagar
    addEdge(6, 7, 1.3);  // Bharat Nagar -> Erragadda
    addEdge(7, 8, 1.2);  // Erragadda -> ESI Hospital
    addEdge(8, 9, 0.9);  // ESI Hospital -> SR Nagar
    addEdge(9, 10, 1.1); // SR Nagar -> Ameerpet (INTERCHANGE)
    addEdge(10, 11, 1.2); // Ameerpet -> Punjagutta
    addEdge(11, 12, 1.0); // Punjagutta -> Irrum Manzil
    addEdge(12, 13, 1.3); // Irrum Manzil -> Khairatabad
    addEdge(13, 14, 1.1); // Khairatabad -> Lakdikapul
    addEdge(14, 15, 1.0); // Lakdikapul -> Assembly
    addEdge(15, 16, 0.8); // Assembly -> Nampally
    addEdge(16, 17, 0.9); // Nampally -> Gandhi Bhavan
    addEdge(17, 18, 1.2); // Gandhi Bhavan -> Osmania Medical College
    addEdge(18, 19, 0.9); // Osmania Medical College -> MGBS (INTERCHANGE)
    addEdge(19, 20, 1.1); // MGBS -> Malakpet
    addEdge(20, 21, 1.0); // Malakpet -> New Market
    addEdge(21, 22, 1.2); // New Market -> Musarambagh
    addEdge(22, 23, 1.4); // Musarambagh -> Dilsukhnagar
    addEdge(23, 24, 1.1); // Dilsukhnagar -> Chaitanyapuri
    addEdge(24, 25, 1.3); // Chaitanyapuri -> Victoria Memorial
    addEdge(25, 26, 1.4); // Victoria Memorial -> LB Nagar

    // ---------------------------------------------------------
    // GREEN LINE DISTANCES (IDs 27 to 34)
    // ---------------------------------------------------------
    addEdge(27, 28, 1.2); // JBS Parade Ground -> Secunderabad West
    addEdge(28, 29, 1.4); // Secunderabad West -> Gandhi Hospital
    addEdge(29, 30, 0.9); // Gandhi Hospital -> Musheerabad
    addEdge(30, 31, 1.1); // Musheerabad -> RTC X Roads
    addEdge(31, 32, 1.0); // RTC X Roads -> Chikkadpally
    addEdge(32, 33, 0.9); // Chikkadpally -> Narayanaguda
    addEdge(33, 34, 1.2); // Narayanaguda -> Sultan Bazar

    // Green Line connects to Red Line at MGBS
    addEdge(34, 19, 0.8); // Sultan Bazar -> MGBS (INTERCHANGE)

    // ---------------------------------------------------------
    // BLUE LINE DISTANCES (IDs 35 to 56)
    // ---------------------------------------------------------
    addEdge(35, 36, 1.3); // Nagole -> Uppal
    addEdge(36, 37, 1.1); // Uppal -> Stadium
    addEdge(37, 38, 1.2); // Stadium -> NGRI
    addEdge(38, 39, 1.0); // NGRI -> Habsiguda
    addEdge(39, 40, 1.4); // Habsiguda -> Tarnaka
    addEdge(40, 41, 1.3); // Tarnaka -> Mettuguda
    addEdge(41, 42, 1.5); // Mettuguda -> Secunderabad East
    addEdge(42, 43, 1.6); // Secunderabad East -> Parade Ground (INTERCHANGE)
    addEdge(43, 44, 1.2); // Parade Ground -> Paradise
    addEdge(44, 45, 1.1); // Paradise -> Rasoolpura
    addEdge(45, 46, 1.0); // Rasoolpura -> Prakash Nagar
    addEdge(46, 47, 1.4); // Prakash Nagar -> Begumpet

    // Blue line passes through Red Line at Ameerpet (ID 10)
    addEdge(47, 10, 1.5); // Begumpet -> Ameerpet (INTERCHANGE)
    addEdge(10, 48, 1.1); // Ameerpet -> Madhura Nagar

    addEdge(48, 49, 1.0); // Madhura Nagar -> Yusufguda
    addEdge(49, 50, 1.2); // Yusufguda -> Road No 5 Jubilee Hills
    addEdge(50, 51, 1.1); // Road No 5 -> Jubilee Hills Check Post
    addEdge(51, 52, 1.3); // Jubilee Hills Check Post -> Peddamma Temple
    addEdge(52, 53, 1.4); // Peddamma Temple -> Madhapur
    addEdge(53, 54, 1.6); // Madhapur -> Durgam Cheruvu
    addEdge(54, 55, 1.2); // Durgam Cheruvu -> HITEC City
    addEdge(55, 56, 1.5); // HITEC City -> Raidurg

    // ---------------------------------------------------------
    // SKYWALK INTERCHANGES (Cross-Line walking distances)
    // ---------------------------------------------------------
    // JBS Parade Ground (Green) is connected to Parade Ground (Blue)
    addEdge(27, 43, 0.2); // 200 meter walk between platforms
}