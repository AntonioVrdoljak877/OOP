#include <iostream>
using namespace std;

struct Member {
    Member() { cout << "M "; }
    ~Member() { cout << "~M "; }
};

struct Base {
    Base() { cout << "B "; }
    virtual ~Base() { cout << "~B "; }

    void hello() const {
        cout << "Base::hello\n";
    }

    virtual void greet() const {
        cout << "Base::greet\n";
    }
};

struct Derived : public Base {
    Member m;

    Derived() { cout << "D\n"; }
    ~Derived() { cout << "~D "; }

    void hello() const {
        cout << "Derived::hello\n";
    }

    void greet() const override {
        cout << "Derived::greet\n";
    }
};

int main() {
    {
        Derived d;
        d.hello();
        d.greet();

        Base& r = d;
        r.hello();
        r.greet();
    }

    cout << '\n';

    Base* p = new Derived;
    p->greet();
    delete p;

    cout << '\n';
    return 0;
}