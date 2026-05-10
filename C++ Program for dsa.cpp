#include <iostream>
#include <map>
#include <algorithm> // for transform
using namespace std;

// CLASS
class Trip {
public:
    float distance;
    float fare;
    string discount;

    Trip(float d, string disc) {
        distance = d;
        discount = disc;
        fare = 0;
    }

    float computeFare(map<int, float>& fareTable) {
        int d = (int)distance;

        if (fareTable.count(d)) {
            fare = fareTable[d]; // lookup using map
        } else {
            float baseFare = 13;
            fare = baseFare + (distance - 4) * 1.5;
        }

        // check discount
        if (discount == "yes" || discount == "y") {
            fare *= 0.8; // 20% discount
        }

        return fare;
    }
};

int main() {
    // MAP
    map<int, float> fareTable;

    fareTable[1] = 13;
    fareTable[2] = 13;
    fareTable[3] = 13;
    fareTable[4] = 13;
    fareTable[5] = 15;
    fareTable[6] = 16.5;
    fareTable[7] = 18;

    float distance;
    string discount;

    cout << "=== Jeepney Fare Calculator ===\n";
    cout << "Enter distance (km): ";
    cin >> distance;

    if (distance <= 0) {
        cout << "Invalid distance.\n";
        return 0;
    }

    cout << "Apply discount? (Yes/No): ";
    cin >> discount;

    // convert input to lowercase
    transform(discount.begin(), discount.end(), discount.begin(), ::tolower);

    // USE CLASS
    Trip trip(distance, discount);
    float fare = trip.computeFare(fareTable);

    cout << "Fare: ₱" << fare << endl;

    return 0;
}