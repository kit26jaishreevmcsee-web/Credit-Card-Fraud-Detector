// FraudShield : Explainable Adaptive Credit Card Fraud Detector
#include <iostream>
#include <string>
#include <cmath>
#include <cstdio>
using namespace std;
struct Txn {
    double amount; int hour; string city;   // rupees, hour 0-23, city
    int minutesGap;     // minutes since last approved transaction
    int wrongPin;       // wrong PIN / CVV attempts
};
struct Profile {        // behaviour learnt for one card holder
    int count; double mean, m2; string lastCity;
    int smallBurst;     // tiny payments in a row
};
int approved = 0, otp = 0, blocked = 0;
void learn(Profile &p, const Txn &t) {      // Welford's online method
    p.count++;
    double d = t.amount - p.mean;  p.mean += d / p.count;
    p.m2 += d * (t.amount - p.mean);
    p.lastCity = t.city;
}
void addRule(int &score, string &why, int points, const string &reason) {
    score += points;  char tag[20];
    sprintf(tag, "   +%2d  ", points);
    why += tag + reason + "\n";
}
int riskScore(Profile &p, const Txn &t, string &why) {
    int score = 0;
    if (p.count >= 3) {                     // Rule 1: unusual amount
        double sd = sqrt(p.m2 / (p.count - 1));
        if (sd < 0.25 * p.mean) sd = 0.25 * p.mean;
        double z = (t.amount - p.mean) / sd;
        if (z > 6)      addRule(score, why, 45, "Amount far above your usual spend");
        else if (z > 3) addRule(score, why, 25, "Amount above your usual spend");
    }
    if (t.city != p.lastCity) {             // Rule 2: location
        if (t.minutesGap < 120)
            addRule(score, why, 40, "Impossible travel: new city too soon");
        else
            addRule(score, why, 10, "New city");
    }
    if (t.hour < 5)                         // Rule 3: odd hours
        addRule(score, why, 15, "Late night transaction");
    if (t.amount < 50 && t.minutesGap < 5)  // Rule 4: card testing
        p.smallBurst++;
    else p.smallBurst = 0;
    if (p.smallBurst >= 3)
        addRule(score, why, 50, "Card testing: many tiny quick payments");
    if (t.wrongPin >= 2)                    // Rule 5: wrong PIN
        addRule(score, why, 30, "Repeated wrong PIN or CVV");
    return score > 100 ? 100 : score;
}
void process(Profile &p, const Txn &t) {
    string why;
    int score = riskScore(p, t, why);
    printf("\nRs.%.2f | %02d:00 | %s | gap %d min | wrong PIN %d\n",
           t.amount, t.hour, t.city.c_str(), t.minutesGap, t.wrongPin);
    printf("Risk score : %d / 100\n", score);
    cout << why;
    if (score >= 60) {
        cout << "Decision   : BLOCKED (fraud suspected)\n";  blocked++;
    } else if (score >= 30) {
        cout << "Decision   : OTP VERIFICATION REQUIRED\n";  otp++;
    } else {
        cout << "Decision   : APPROVED\n";
        approved++;  learn(p, t);   // learn only from safe transactions
    }
}
Profile newCardHolder() {
    Profile p = {0, 0.0, 0.0, "Chennai", 0};
    double history[] = {500, 650, 450, 700, 550, 600};
    for (int i = 0; i < 6; i++) {
        Txn t = {history[i], 12, "Chennai", 600, 0};  learn(p, t);
    }
    return p;
}
int main() {
    Profile p = newCardHolder();
    Txn demo[] = {
        {620,   14, "Chennai", 300, 0}, {2500,  15, "Chennai",  90, 0},
        {45000,  2, "Delhi",    30, 0}, {10,    11, "Chennai", 200, 0},
        {12,    11, "Chennai",   1, 0}, {15,    11, "Chennai",   1, 0},
        {11,    11, "Chennai",   1, 0}, {800,   19, "Mumbai",  600, 2}
    };
    int choice = 0;
    while (true) {
        cout << "\n===== FRAUDSHIELD : CREDIT CARD FRAUD DETECTOR =====\n"
             << "1. Run demo transactions\n2. Check my own transaction\n"
             << "3. Show summary\n4. Exit\nEnter choice: ";
        if (!(cin >> choice) || choice == 4) break;
        if (choice == 1) {
            p = newCardHolder();  approved = otp = blocked = 0;
            for (int i = 0; i < 8; i++) process(p, demo[i]);
        } else if (choice == 2) {
            Txn t;
            cout << "Amount (Rs): ";                 cin >> t.amount;
            cout << "Hour (0-23): ";                 cin >> t.hour;
            cout << "City (one word): ";             cin >> t.city;
            cout << "Minutes since last payment: ";  cin >> t.minutesGap;
            cout << "Wrong PIN attempts: ";          cin >> t.wrongPin;
            if (!cin || t.amount <= 0 || t.hour < 0 || t.hour > 23 ||
                t.minutesGap < 0 || t.wrongPin < 0) {
                cout << "Invalid input. Please try again.\n";
                cin.clear();  cin.ignore(1000, '\n');
            } else process(p, t);
        } else if (choice == 3) {
            printf("\nApproved: %d   OTP: %d   Blocked: %d\n", approved, otp, blocked);
            printf("Usual spend of card holder: Rs.%.2f\n", p.mean);
        } else
            cout << "Please choose 1 to 4.\n";
    }
    cout << "\nThank you for using FraudShield.\n";
    return 0;
}
