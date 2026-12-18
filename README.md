# FraudShield: Explainable Adaptive Credit Card Fraud Detector

Mini project by **Jaishree V M** (Reg. No. 711526BCS101), CSE, Section E,
KIT - Kalaignarkarunanidhi Institute of Technology.

FraudShield learns how a card holder normally spends, then gives every new
transaction a risk score from 0 to 100 with written reasons. It decides to
**approve**, ask for an **OTP**, or **block** the payment. The engine is written in **C++**
using only the standard library.

## Detection rules

| Check | Triggers when | Points |
|---|---|---|
| Unusual amount | More than 6 deviations above usual spend (25 above 3) | 45 |
| Impossible travel | City changes within 120 minutes (10 if later) | 40 |
| Late night | Hour before 5 AM | 15 |
| Card testing | 3 tiny payments (under Rs.50) in a row, each within 5 minutes | 50 |
| Wrong PIN or CVV | 2 or more wrong attempts | 30 |

Score below 30: approved. 30 to 59: OTP required. 60 or more: blocked.
Only approved payments update the card holder's profile (Welford's online mean and variance).

## Run the C++ program

```bash
g++ fraud_detector.cpp -o fraud
./fraud          # on Windows: fraud.exe
```

Menu: 1 demo transactions, 2 check your own transaction, 3 summary, 4 exit.

## Web prototype

Open `docs/index.html` in any browser. It runs the same rules in JavaScript.
With GitHub Pages (Settings > Pages > Deploy from branch > `main` > `/docs`) it is served online.

## Repository contents

- `fraud_detector.cpp` - main program
- `docs/index.html` - web prototype
- `report/` - mini project report, program output and full code (PDF)

This is a teaching model using sample data. It is not connected to any bank.
