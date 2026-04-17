#include <iostream>
#include <iomanip>
#include <vector>
#include <tuple>
#include <string>
#include <stdexcept>
#include <map>
using namespace std;

map<string, double> checkout_with_loyalty(vector<tuple<string,string,int,double>> items, bool is_member, string payment_method, string promo_code = "PROMO10") {
    double grand_total = 0.0;
    int total_quantity = 0;

    for (auto& item : items) {
        string code = get<0>(item);
        int qty = get<2>(item);
        double price = get<3>(item);
        double item_total = qty * price;

        if (code == promo_code) {
            double promo_discount = item_total * 0.10;
            item_total -= promo_discount;
            cout << fixed << setprecision(2);
            cout << "Promo Discount on " << code << ": Rs." << promo_discount << endl;
        }

        grand_total += item_total;
        total_quantity += qty;
        cout << fixed << setprecision(2);
        cout << "Item Total: Rs." << (qty * price) << endl;
    }

    if (grand_total > 10000) {
        double discount = grand_total * 0.10;
        grand_total -= discount;
        cout << "10% Discount applied: Rs." << discount << endl;
    }

    if (total_quantity > 20) {
        double qty_discount = grand_total * 0.05;
        grand_total -= qty_discount;
        cout << "5% Quantity Discount applied: Rs." << qty_discount << endl;
    }

    if (is_member) {
        double mem_discount = grand_total * 0.02;
        grand_total -= mem_discount;
        cout << "2% Membership Discount applied: Rs." << mem_discount << endl;
    }

    double tax = 0.0;
    if (grand_total < 5000) {
        tax = grand_total * 0.05;
    } else if (grand_total <= 20000) {
        tax = grand_total * 0.10;
    } else {
        tax = grand_total * 0.15;
    }
    cout << "Tax Applied: Rs." << tax << endl;
    grand_total += tax;

    if (payment_method == "card") {
        double surcharge = grand_total * 0.02;
        cout << "Card Surcharge (2%): Rs." << surcharge << endl;
        grand_total += surcharge;
    } else if (payment_method == "upi") {
        cout << "UPI Payment - No surcharge applied." << endl;
    } else if (payment_method == "cash") {
        cout << "Cash Payment - No surcharge applied." << endl;
    }

    if (grand_total < 500) {
        throw invalid_argument("Minimum purchase value of Rs.500 is required.");
    }

    int loyalty_points = (int)(grand_total / 100);

    map<string, double> result;
    result["final_total"] = grand_total;
    result["loyalty_points"] = (double)loyalty_points;

    return result;
}

int main() {
    vector<tuple<string,string,int,double>> items;
    char another;

    do {
        string code, description;
        int quantity;
        double price;

        cout << "\nEnter item code: ";
        cin >> code;
        cin.ignore();
        cout << "Enter item description: ";
        getline(cin, description);
        cout << "Enter quantity: ";
        cin >> quantity;
        cout << "Enter price per unit: ";
        cin >> price;

        items.push_back(make_tuple(code, description, quantity, price));

        cout << "Add another item? (y/n): ";
        cin >> another;

    } while (another == 'y' || another == 'Y');

    char member_char;
    cout << "\nIs the customer a member? (y/n): ";
    cin >> member_char;
    bool is_member = (member_char == 'y' || member_char == 'Y');

    string payment_method;
    cout << "\nSelect payment method:" << endl;
    cout << "1. cash" << endl;
    cout << "2. card" << endl;
    cout << "3. upi" << endl;
    cout << "Enter payment method (cash/card/upi): ";
    cin >> payment_method;

    try {
        cout << "\n# BILL SUMMARY #" << endl;
        map<string, double> result = checkout_with_loyalty(items, is_member, payment_method);

        double final_total = result["final_total"];
        int loyalty_points = (int)result["loyalty_points"];

        cout << "" << endl;
        cout << fixed << setprecision(2);
        cout << "Final Payable Amount: Rs." << final_total << endl;
        cout << "" << endl;

        string mobile;
        cout << "\nEnter your mobile number to receive loyalty points: ";
        cin >> mobile;

        cout << "\n# LOYALTY POINTS #" << endl;
        cout << "You have earned " << loyalty_points << " loyalty points!" << endl;
        cout << "Your credited amount code will be shared to " << mobile << " shortly." << endl;
        cout << "" << endl;

    } catch (const invalid_argument& e) {
        cout << "\nERROR: " << e.what() << endl;
        cout << "Invoice cannot be generated." << endl;
    }

    return 0;
}