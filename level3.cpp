#include <iostream>
#include <iomanip>
#include <string>

using namespace std;

double apply_tax(double total) {
    double tax = 0.0;
    if (total < 5000) {
        tax = total * 0.05;
    } else if (total <= 20000) {
        tax = total * 0.10;
    } else {
        tax = total * 0.15;
    }
    cout << fixed << setprecision(2);
    cout << "Tax Applied: Rs. " << tax << endl;
    return tax;
}

int main() {
    double grand_total = 0.0;
    int total_quantity = 0;
    char another;

    do {
        string code, description;
        int quantity;
        double price;

        cout << "\nEnter item code: ";
        cin >> code;
        cin.ignore(); // Clear the newline before getline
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
        cout << "Item Total: Rs. " << item_total << endl;
        cout << "Add another item? (y/n): ";
        cin >> another;

    } while (another == 'y' || another == 'Y');

    char member_char;
    cout << "\nIs the customer a member? (y/n): ";
    cin >> member_char;
    bool is_member = (member_char == 'y' || member_char == 'Y');

    // Apply discounts
    cout << "\n--- Summary ---\n";
    if (grand_total > 10000) {
        double discount = grand_total * 0.10;
        grand_total -= discount;
        cout << "10% Discount applied: Rs. " << discount << endl;
    }

    if (total_quantity > 20) {
        double qty_discount = grand_total * 0.05;
        grand_total -= qty_discount;
        cout << "5% Quantity Discount applied: Rs. " << qty_discount << endl;
    }

    if (is_member) {
        double mem_discount = grand_total * 0.02;
        grand_total -= mem_discount;
        cout << "2% Membership Discount applied: Rs. " << mem_discount << endl;
    }

    // Apply tax
    double tax = apply_tax(grand_total);
    grand_total += tax;

    cout << "Final Grand Total after tax: Rs. " << grand_total << endl;

    return 0;
}