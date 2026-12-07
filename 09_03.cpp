#include <iostream>
#include <stdexcept>
#include <string>
using namespace std;

class Trace {
    string name;

public:
    Trace(const string& n) : name(n) {
        cout << "+" << name << ' ';
    }

    ~Trace() {
        cout << "-" << name << ' ';
    }
};

void load_enemies() {
    Trace c("c");
    throw out_of_range("nema neprijatelja");
    cout << "load_enemies kraj ";
}

void load_map() {
    Trace b("b");
    load_enemies();
    cout << "load_map kraj ";
}

void load_level() {
    Trace a("a");

    try {
        load_map();
    }
    catch (const invalid_argument& e) {
        cout << "| load_level: " << e.what() << ' ';
    }

    cout << "load_level kraj ";
}

int main() {
    try {
        load_level();
    }
    catch (const logic_error& e) {
        cout << "| main logic_error: " << e.what() << ' ';
    }
    catch (const exception& e) {
        cout << "| main exception: " << e.what() << ' ';
    }

    cout << "| kraj\n";

    return 0;
}