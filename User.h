#ifndef USER_H
#define USER_H

#include <iostream>
using namespace std;

class User {
protected:
    string name;

public:
    User(string n);
    virtual void display();
};

class Student : public User {
private:
    int studentID;

public:
    Student(string n, int id);
    void display();
};

#endif
