#include <iostream>
#include <iomanip>
#include <vector>
#include <tuple>
#include <string>
using namespace std;

double calculate_with_promo(vector<tuple<string,string,int,double>> items, bool is_member, string promo_code = "PROMO10") {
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
    }

    if (grand_total > 10000) {
        double discount = grand_total * 0.10;
        grand_total -= discount;
        cout << fixed << setprecision(2);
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

    return grand_total;
}

int main() {
    vector<tuple<string,string,int,double>> items = {
        {"PROMO10", "Special Item", 2, 1000},
        {"REG", "Regular", 5, 200}
    };
    bool is_member = false;

    double final_total = calculate_with_promo(items, is_member);
    cout << fixed << setprecision(2);
    cout << "Final Total: Rs." << final_total << endl;

    return 0;
}
