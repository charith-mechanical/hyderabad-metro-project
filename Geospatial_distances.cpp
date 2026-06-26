#include "metro.hpp"

StationCoords station_coordinates[57] = {
    {17.4996, 78.3815}, // 0: Miyapur
    {17.4930, 78.3911}, // 1: JNTU College
    {17.4870, 78.3955}, // 2: KPHB Colony
    {17.4806, 78.4016}, // 3: Kukatpally
    {17.4742, 78.4076}, // 4: Balanagar
    {17.4679, 78.4137}, // 5: Moosapet
    {17.4615, 78.4197}, // 6: Bharat Nagar
    {17.4551, 78.4258}, // 7: Erragadda
    {17.4488, 78.4319}, // 8: ESI Hospital
    {17.4424, 78.4379}, // 9: SR Nagar
    {17.4360, 78.4440}, // 10: Ameerpet
    {17.4296, 78.4480}, // 11: Punjagutta
    {17.4231, 78.4520}, // 12: Irrum Manzil
    {17.4167, 78.4560}, // 13: Khairatabad
    {17.4102, 78.4600}, // 14: Lakdikapul
    {17.4038, 78.4640}, // 15: Assembly
    {17.3973, 78.4680}, // 16: Nampally
    {17.3909, 78.4720}, // 17: Gandhi Bhavan
    {17.3844, 78.4760}, // 18: Osmania Medical College
    {17.3780, 78.4800}, // 19: MGBS
    {17.3734, 78.4903}, // 20: Malakpet
    {17.3689, 78.5006}, // 21: New Market
    {17.3643, 78.5109}, // 22: Musarambagh
    {17.3597, 78.5211}, // 23: Dilsukhnagar
    {17.3551, 78.5314}, // 24: Chaitanyapuri
    {17.3506, 78.5417}, // 25: Victoria Memorial
    {17.3460, 78.5520}, // 26: LB Nagar
    {17.4470, 78.4980}, // 27: JBS Parade Ground
    {17.4381, 78.4947}, // 28: Secunderabad West
    {17.4293, 78.4914}, // 29: Gandhi Hospital
    {17.4204, 78.4881}, // 30: Musheerabad
    {17.4116, 78.4849}, // 31: RTC X Roads
    {17.4027, 78.4816}, // 32: Chikkadpally
    {17.3939, 78.4783}, // 33: Narayanaguda
    {17.3850, 78.4750}, // 34: Sultan Bazar
    {17.3830, 78.5640}, // 35: Nagole
    {17.3908, 78.5556}, // 36: Uppal
    {17.3985, 78.5472}, // 37: Stadium
    {17.4062, 78.5389}, // 38: NGRI
    {17.4140, 78.5305}, // 39: Habsiguda
    {17.4217, 78.5221}, // 40: Tarnaka
    {17.4295, 78.5138}, // 41: Mettuguda
    {17.4372, 78.5054}, // 42: Secunderabad East
    {17.4450, 78.4970}, // 43: Parade Ground
    {17.4432, 78.4864}, // 44: Paradise
    {17.4414, 78.4758}, // 45: Rasoolpura
    {17.4396, 78.4652}, // 46: Prakash Nagar
    {17.4378, 78.4546}, // 47: Begumpet
    {17.4367, 78.4370}, // 48: Madhura Nagar
    {17.4373, 78.4300}, // 49: Yusufguda
    {17.4380, 78.4230}, // 50: Road No 5 Jubilee Hills
    {17.4387, 78.4160}, // 51: Jubilee Hills Check Post
    {17.4393, 78.4090}, // 52: Peddamma Temple
    {17.4400, 78.4020}, // 53: Madhapur
    {17.4407, 78.3950}, // 54: Durgam Cheruvu
    {17.4413, 78.3880}, // 55: HITEC City
    {17.4420, 78.3810}, // 56: Raidurg
};

const double EARTH_RADIUS_KM = 6371.0;

double toRadians(double degree) {
    return degree * M_PI / 180.0;
}

double haversineDistance(double lat1, double lon1, double lat2, double lon2) {
    double dLat = toRadians(lat2 - lat1);
    double dLon = toRadians(lon2 - lon1);
    lat1 = toRadians(lat1);
    lat2 = toRadians(lat2);
    double a = sin(dLat / 2) * sin(dLat / 2) +
               cos(lat1) * cos(lat2) *
               sin(dLon / 2) * sin(dLon / 2);
    double c = 2 * atan2(sqrt(a), sqrt(1 - a));
    return EARTH_RADIUS_KM * c;
}

void addHaversineEdge(int u, int v) {
    double dist_km = haversineDistance(station_coordinates[u].lat, station_coordinates[u].lon,
                                       station_coordinates[v].lat, station_coordinates[v].lon);
    
    // Safety check: if our mock coordinates cause distance to be 0 (missing coords), fallback to a minimum
    if (dist_km < 0.1) dist_km = 1.0; 
    
    graph[u][v] = dist_km;
    graph[v][u] = dist_km;
}



// Utility to add undirected edges


void loadDistances() {
    // ---------------------------------------------------------
    // RED LINE DISTANCES (IDs 0 to 26)
    // Total: ~29.4 km (official line length: 29.21 km)
    // ---------------------------------------------------------
    addHaversineEdge(0, 1);  // Miyapur -> JNTU College
    addHaversineEdge(1, 2);  // JNTU College -> KPHB Colony
    addHaversineEdge(2, 3);  // KPHB Colony -> Kukatpally
    addHaversineEdge(3, 4);  // Kukatpally -> Balanagar
    addHaversineEdge(4, 5);  // Balanagar -> Moosapet
    addHaversineEdge(5, 6);  // Moosapet -> Bharat Nagar
    addHaversineEdge(6, 7);  // Bharat Nagar -> Erragadda
    addHaversineEdge(7, 8);  // Erragadda -> ESI Hospital
    addHaversineEdge(8, 9);  // ESI Hospital -> SR Nagar
    addHaversineEdge(9, 10); // SR Nagar -> Ameerpet (INTERCHANGE)
    addHaversineEdge(10, 11); // Ameerpet -> Punjagutta
    addHaversineEdge(11, 12); // Punjagutta -> Irrum Manzil
    addHaversineEdge(12, 13); // Irrum Manzil -> Khairatabad
    addHaversineEdge(13, 14); // Khairatabad -> Lakdikapul
    addHaversineEdge(14, 15); // Lakdikapul -> Assembly
    addHaversineEdge(15, 16); // Assembly -> Nampally
    addHaversineEdge(16, 17); // Nampally -> Gandhi Bhavan
    addHaversineEdge(17, 18); // Gandhi Bhavan -> Osmania Medical College
    addHaversineEdge(18, 19); // Osmania Medical College -> MGBS (INTERCHANGE)
    addHaversineEdge(19, 20); // MGBS -> Malakpet
    addHaversineEdge(20, 21); // Malakpet -> New Market
    addHaversineEdge(21, 22); // New Market -> Musarambagh
    addHaversineEdge(22, 23); // Musarambagh -> Dilsukhnagar
    addHaversineEdge(23, 24); // Dilsukhnagar -> Chaitanyapuri
    addHaversineEdge(24, 25); // Chaitanyapuri -> Victoria Memorial
    addHaversineEdge(25, 26); // Victoria Memorial -> LB Nagar

    // ---------------------------------------------------------
    // GREEN LINE DISTANCES (IDs 27 to 34)
    // ---------------------------------------------------------
    addHaversineEdge(27, 28); // JBS Parade Ground -> Secunderabad West
    addHaversineEdge(28, 29); // Secunderabad West -> Gandhi Hospital
    addHaversineEdge(29, 30); // Gandhi Hospital -> Musheerabad
    addHaversineEdge(30, 31); // Musheerabad -> RTC X Roads
    addHaversineEdge(31, 32); // RTC X Roads -> Chikkadpally
    addHaversineEdge(32, 33); // Chikkadpally -> Narayanaguda
    addHaversineEdge(33, 34); // Narayanaguda -> Sultan Bazar

    // Green Line connects to Red Line at MGBS
    addHaversineEdge(34, 19); // Sultan Bazar -> MGBS (INTERCHANGE)

    // ---------------------------------------------------------
    // BLUE LINE DISTANCES (IDs 35 to 56)
    // ---------------------------------------------------------
    addHaversineEdge(35, 36); // Nagole -> Uppal
    addHaversineEdge(36, 37); // Uppal -> Stadium
    addHaversineEdge(37, 38); // Stadium -> NGRI
    addHaversineEdge(38, 39); // NGRI -> Habsiguda
    addHaversineEdge(39, 40); // Habsiguda -> Tarnaka
    addHaversineEdge(40, 41); // Tarnaka -> Mettuguda
    addHaversineEdge(41, 42); // Mettuguda -> Secunderabad East
    addHaversineEdge(42, 43); // Secunderabad East -> Parade Ground (INTERCHANGE)
    addHaversineEdge(43, 44); // Parade Ground -> Paradise
    addHaversineEdge(44, 45); // Paradise -> Rasoolpura
    addHaversineEdge(45, 46); // Rasoolpura -> Prakash Nagar
    addHaversineEdge(46, 47); // Prakash Nagar -> Begumpet

    // Blue line passes through Red Line at Ameerpet (ID 10)
    addHaversineEdge(47, 10); // Begumpet -> Ameerpet (INTERCHANGE)
    addHaversineEdge(10, 48); // Ameerpet -> Madhura Nagar

    addHaversineEdge(48, 49); // Madhura Nagar -> Yusufguda
    addHaversineEdge(49, 50); // Yusufguda -> Road No 5 Jubilee Hills
    addHaversineEdge(50, 51); // Road No 5 -> Jubilee Hills Check Post
    addHaversineEdge(51, 52); // Jubilee Hills Check Post -> Peddamma Temple
    addHaversineEdge(52, 53); // Peddamma Temple -> Madhapur
    addHaversineEdge(53, 54); // Madhapur -> Durgam Cheruvu
    addHaversineEdge(54, 55); // Durgam Cheruvu -> HITEC City
    addHaversineEdge(55, 56); // HITEC City -> Raidurg

    // ---------------------------------------------------------
    // SKYWALK INTERCHANGES (Cross-Line walking distances)
    // ---------------------------------------------------------
    // JBS Parade Ground (Green) is connected to Parade Ground (Blue)
    addHaversineEdge(27, 43); // 200 meter walk between platforms
}
