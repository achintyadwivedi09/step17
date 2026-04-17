#include <iostream>
#include <iomanip>
#include <vector>
#include <tuple>
#include <string>
using namespace std;

double calculate_total_with_membership(vector<tuple<string,string,int,double>> items, bool is_member) {
    double grand_total = 0.0;
    int total_quantity = 0;

    for (auto& item : items) {
        int qty = get<2>(item);
        double price = get<3>(item);
        double item_total = qty * price;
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

    return grand_total;
}

int main() {
    vector<tuple<string,string,int,double>> items = {
        {"A1", "Widget", 15, 500},
        {"B2", "Gadget", 10, 300}
    };
    bool is_member = true;

    double final_total = calculate_total_with_membership(items, is_member);
    cout << fixed << setprecision(2);
    cout << "Final Total: Rs." << final_total << endl;

    return 0;
}