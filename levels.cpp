#include <iostream>
#include <iomanip>
#include <string>
using namespace std;

int main() {
    double grand_total = 0.0;
    int total_quantity = 0;
    char another;

    do {
        string code, description;
        int quantity;
        double price;

        cout << "Enter item code: ";
        cin >> code;
        cin.ignore();
        cout << "Enter item description: ";
        getline(cin, description);
        cout << "Enter quantity: ";
        cin >> quantity;
        cout << "Enter price per unit: ";
        cin >> price;

        double item_total = quantity * price;
        grand_total += item_total;
        total_quantity += quantity;

        cout << fixed << setprecision(2);
        cout << "Item Total: Rs." << item_total << endl;
        cout << "Add another item? (y/n): ";
        cin >> another;

    } while (another == 'y' || another == 'Y');

    // Discounts applied in CORRECT order: 10% first, then 5%
    if (grand_total > 10000) {
        double discount = grand_total * 0.10;
        grand_total -= discount;
        cout << "10% Discount applied: Rs." << discount << endl;
    }

    if (total_quantity > 20) {
        double quantity_discount = grand_total * 0.05;
        grand_total -= quantity_discount;
        cout << "5% Quantity Discount applied: Rs." << quantity_discount << endl;
    }

    cout << "Final Grand Total after discounts: Rs." << grand_total << endl;

    return 0;
}