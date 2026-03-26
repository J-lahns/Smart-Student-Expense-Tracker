#include "Expense.h"

Expense::Expense() {
    category = "None";
    amount = 0;
}

Expense::Expense(string c, float a) {
    category = c;
    amount = a;
}

void Expense::setExpense(string c, float a) {
    category = c;
    amount = a;
}

float Expense::getAmount() {
    return amount;
}

string Expense::getCategory() {
    return category;
}

void Expense::display() {
    cout << category << " : KES " << amount << endl;
}

Expense Expense::operator+(Expense e) {
    return Expense("Total", amount + e.amount);
}
