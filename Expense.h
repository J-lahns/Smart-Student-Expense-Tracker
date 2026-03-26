#ifndef EXPENSE_H
#define EXPENSE_H

#include <iostream>
using namespace std;

class Expense {
private:
    string category;
    float amount;

public:
    Expense();
    Expense(string c, float a);

    void setExpense(string c, float a);
    float getAmount();

    string getCategory(); // ✅ NOW PUBLIC

    void display();

    Expense operator+(Expense e);
};

#endif
