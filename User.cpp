#include "User.h"

User::User(string n) {
    name = n;
}

void User::display() {
    cout << "User: " << name << endl;
}

Student::Student(string n, int id) : User(n) {
    studentID = id;
}

void Student::display() {
    cout << "Name: " << name << endl;
    cout << "ID: " << studentID << endl;
}
