#include "metro.hpp"

// Generates a random 8-character alphanumeric PNR, uppercase letters + digits.
string generatePNR() {
    static bool seeded = false;
    if (!seeded) { srand((unsigned)time(0) ^ (unsigned)clock()); seeded = true; }

    const string charset = "ABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789";
    string pnr;
    for (int i = 0; i < 8; i++) {
        pnr += charset[rand() % charset.size()];
    }
    return pnr;
}

// Prints a mock ASCII-art "QR code" block to the terminal. This is purely
// decorative/illustrative - it is not a real scannable QR code, just a
// stylized placeholder block themed around the PNR.
void printMockQR(const string& pnr) {
    cout << "\n";
    cout << "  +--------------------+\n";
    cout << "  |  []  []  []  []    |\n";
    cout << "  |    []  []    []    |\n";
    cout << "  |  []    []  []  []  |\n";
    cout << "  |    []  [QR]  []    |\n";
    cout << "  |  []  []    []      |\n";
    cout << "  |    []  []  []  []  |\n";
    cout << "  |  []    []    []    |\n";
    cout << "  +--------------------+\n";
    cout << "      PNR: " << pnr << "\n\n";
}

// Simulated return-ticket fare: cheaper than buying two singles, but not
// half price (real-world return tickets price at a premium over half of
// 2x single). NOT an official HMRL figure - see metro.hpp note.
double computeReturnFare(double one_way_fare) {
    return one_way_fare * RETURN_TICKET_MULTIPLIER;
}

// Simulated student discount on the base single fare. NOT an official
// HMRL figure - see metro.hpp note.
double computeStudentFare(double base_fare) {
    return base_fare * (1.0 - STUDENT_PASS_DISCOUNT);
}
