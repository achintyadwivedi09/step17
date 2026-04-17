#include <iostream>
#include <iomanip>
#include <vector>
#include <tuple>
#include <string>
#include <stdexcept>
using namespace std;

double generate_invoice(vector<tuple<string,string,int,double>> items, bool is_member, string payment_method, string promo_code = "PROMO10") {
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

    // Tax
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

    // Payment method
    if (payment_method == "card") {
        double surcharge = grand_total * 0.02;
        cout << "Card Surcharge (2%): Rs." << surcharge << endl;
        grand_total += surcharge;
    } else if (payment_method == "upi") {
        cout << "UPI Payment - No surcharge applied." << endl;
    } else if (payment_method == "cash") {
        cout << "Cash Payment - No surcharge applied." << endl;
    }

    // Minimum purchase check — last step
    if (grand_total < 500) {
        throw invalid_argument("Minimum purchase value of Rs.500 is required.");
    }

    return grand_total;
}

int main() {
    vector<tuple<string,string,int,double>> items;
    char another;

    // Item entry loop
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

    // Membership
    char member_char;
    cout << "\nIs the customer a member? (y/n): ";
    cin >> member_char;
    bool is_member = (member_char == 'y' || member_char == 'Y');

    // Payment method
    string payment_method;
    cout << "\nSelect payment method:" << endl;
    cout << "1. cash" << endl;
    cout << "2. card" << endl;
    cout << "3. upi" << endl;
    cout << "Enter payment method (cash/card/upi): ";
    cin >> payment_method;

    // Try-catch to handle minimum purchase error
    try {
        cout << "\n. BILL SUMMARY ." << endl;
        double final_total = generate_invoice(items, is_member, payment_method);
        cout << "." << endl;
        cout << fixed << setprecision(2);
        cout << "Final Payable Amount: Rs." << final_total << endl;
        cout << "." << endl;
    } catch (const invalid_argument& e) {
        cout << "\nERROR: " << e.what() << endl;
        cout << "Invoice cannot be generated." << endl;
    }

    return 0;
}