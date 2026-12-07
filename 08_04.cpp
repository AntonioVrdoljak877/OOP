#include <iostream>
#include <string>
#include <vector>
using namespace std;

class Item {
    string title;

public:
    Item(string t) : title(t) {}

    virtual ~Item() = default;

    virtual void print() const {
        cout << title;
    }
};

class Book : public Item {
    string author;

public:
    Book(string t, string a)
        : Item(t), author(a) {}

    void print() const override {
        Item::print();
        cout << " (" << author << ")";
    }
};

class Film : public Item {
    int duration;

public:
    Film(string t, int d)
        : Item(t), duration(d) {}

    void print() const override {
        Item::print();
        cout << " [" << duration << " min]";
    }
};

class Member {
    string name;
    vector<Item*> items;

public:
    Member(string n) : name(n) {}

    void add(Item* item) {
        items.push_back(item);
    }

    Item* remove(int i) {
        if (i < 0 || i >= (int)items.size())
            return nullptr;

        Item* item = items[i];
        items.erase(items.begin() + i);

        return item;
    }

    void print() const {
        cout << name << ":";

        for (Item* item : items) {
            cout << " ";
            item->print();
        }

        cout << '\n';
    }
};

class Library {
    vector<Item*> items;

public:
    void add(Item* item) {
        items.push_back(item);
    }

    bool lend(int i, Member& member) {
        if (i < 0 || i >= (int)items.size())
            return false;

        member.add(items[i]);
        items.erase(items.begin() + i);

        return true;
    }

    void take_back(Member& member, int i) {
        Item* item = member.remove(i);

        if (item != nullptr)
            items.push_back(item);
    }

    void print() const {
        cout << "knjiznica:";

        for (Item* item : items) {
            cout << " ";
            item->print();
        }

        cout << '\n';
    }
};

int main() {
    Book dune("Dina", "Frank Herbert");
    Film dune_film("Dina", 155);
    Book odyssey("2001: Odiseja u svemiru",
                 "Arthur C. Clarke");

    Library lib;

    lib.add(&dune);
    lib.add(&dune_film);
    lib.add(&odyssey);
    lib.print();

    Member ana("Ana");

    lib.lend(1, ana);
    cout << lib.lend(5, ana) << '\n';

    lib.print();
    ana.print();

    lib.take_back(ana, 0);

    lib.print();
    ana.print();

    return 0;
}