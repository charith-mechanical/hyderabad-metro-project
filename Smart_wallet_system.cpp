#include "metro.hpp"

bool cardExists(const string& card_id) {
    return smartcard_balances.count(card_id) > 0;
}

// Creates a new card with the given starting balance, or tops up an
// existing one. Both "first purchase" and "recharge" go through this
// single entry point since the underlying operation (increase balance)
// is identical.
void createOrRechargeCard(const string& card_id, double amount) {
    if (!cardExists(card_id)) {
        smartcard_balances[card_id] = 0.0;
        active_journeys[card_id] = ActiveJourney(); // not in progress
    }
    smartcard_balances[card_id] += amount;
}

bool hasMinimumBalance(const string& card_id) {
    if (!cardExists(card_id)) return false;
    return smartcard_balances[card_id] >= MIN_SMARTCARD_BALANCE;
}

// Attempts to deduct `amount` from the card. Returns false (and leaves the
// balance untouched) if funds are insufficient, so callers can react instead
// of silently going negative.
bool deductFare(const string& card_id, double amount) {
    if (!cardExists(card_id)) return false;
    if (smartcard_balances[card_id] < amount) return false;
    smartcard_balances[card_id] -= amount;
    return true;
}
