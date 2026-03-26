#include <iostream>
#include <fstream>
#include <limits>
#include "Expense.h"
#include "User.h"

using namespace std;

int main() {

    Student s("Junior", 101);
    s.display();

    int choice;
    int count = 0;

    string cat;
    float amt;

    Expense expenses[100];

    // ================= LOAD FROM FILE =================
    ifstream file("expenses.txt");

    while (getline(file, cat)) {
        int pos = cat.find_last_of(' ');

        if (pos != string::npos) {
            try {
                string name = cat.substr(0, pos);
                float value = stof(cat.substr(pos + 1));

                expenses[count].setExpense(name, value);
                count++;
            } catch (...) {
                // skip bad lines
            }
        }
    }
    file.close();

    do {
        cout << "\n==============================" << endl;
        cout << "   SMART EXPENSE MANAGER PRO  " << endl;
        cout << "==============================" << endl;
        cout << "1. Add Expense" << endl;
        cout << "2. View Expenses" << endl;
        cout << "3. Calculate Total" << endl;
        cout << "4. Search by Category" << endl;
        cout << "5. Category Summary" << endl;
        cout << "6. Sort Expenses" << endl;
        cout << "7. Exit" << endl;
        cout << "Enter choice: ";
        cin >> choice;

        cin.ignore(numeric_limits<streamsize>::max(), '\n'); // 🔥 FIX

        switch (choice) {

        case 1: {
            if (count < 100) {

                cout << "Enter category: ";
                getline(cin, cat);

                cout << "Enter amount: ";
                cin >> amt;

                cin.ignore(numeric_limits<streamsize>::max(), '\n'); // 🔥 FIX

                if (amt < 0) {
                    cout << "Invalid amount!" << endl;
                    break;
                }

                expenses[count].setExpense(cat, amt);

                ofstream outFile("expenses.txt", ios::app);
                outFile << cat << " " << amt << endl;
                outFile.close();

                count++;

                cout << "[SUCCESS] Expense saved!" << endl;
            }
            break;
        }

        case 2:
            cout << "\n--- Expense List ---" << endl;
            for (int i = 0; i < count; i++) {
                expenses[i].display();
            }
            break;

        case 3: {
            Expense total;

            for (int i = 0; i < count; i++) {
                total = total + expenses[i];
            }

            cout << "\nTotal: ";
            total.display();
            break;
        }

        case 4: {
            string search;

            cout << "Enter category: ";
            getline(cin, search);

            bool found = false;

            for (int i = 0; i < count; i++) {
                if (expenses[i].getCategory() == search) {
                    expenses[i].display();
                    found = true;
                }
            }

            if (!found) {
                cout << "No results found." << endl;
            }
            break;
        }

        case 5: {
            float food = 0, transport = 0, rent = 0;

            for (int i = 0; i < count; i++) {
                string c = expenses[i].getCategory();

                if (c == "Food") food += expenses[i].getAmount();
                else if (c == "Transport") transport += expenses[i].getAmount();
                else if (c == "Rent") rent += expenses[i].getAmount();
            }

            cout << "\nCATEGORY SUMMARY" << endl;
            cout << "Food: " << food << endl;
            cout << "Transport: " << transport << endl;
            cout << "Rent: " << rent << endl;
            break;
        }

        case 6:
            for (int i = 0; i < count - 1; i++) {
                for (int j = 0; j < count - i - 1; j++) {
                    if (expenses[j].getAmount() < expenses[j + 1].getAmount()) {
                        Expense temp = expenses[j];
                        expenses[j] = expenses[j + 1];
                        expenses[j + 1] = temp;
                    }
                }
            }

            cout << "Sorted successfully!" << endl;
            break;

        case 7:
            cout << "Exiting..." << endl;
            break;

        default:
            cout << "Invalid choice!" << endl;
        }

    } while (choice != 7);

    return 0;
}
