#include <iostream>
#include <memory>
#include <stdexcept>
#include <string>
#include <vector>
using namespace std;

class Enemy {
protected:
    string name;

public:
    Enemy(const string& n) : name(n) {}

    virtual ~Enemy() {}

    virtual void update() = 0;

    const string& get_name() const {
        return name;
    }
};

class Goblin : public Enemy {
public:
    Goblin() : Enemy("Goblin") {}

    ~Goblin() override {
        cout << "~Goblin\n";
    }

    void update() override {
        cout << "Goblin trci\n";
    }
};

class Bat : public Enemy {
public:
    Bat() : Enemy("Bat") {}

    ~Bat() override {
        cout << "~Bat\n";
    }

    void update() override {
        cout << "Bat leti\n";
    }
};

unique_ptr<Enemy> spawn(const string& type) {
    if (type == "goblin")
        return make_unique<Goblin>();

    if (type == "bat")
        return make_unique<Bat>();

    throw invalid_argument("nepoznat neprijatelj: " + type);
}

int main() {
    vector<unique_ptr<Enemy>> enemies;

    enemies.push_back(spawn("goblin"));
    enemies.push_back(spawn("bat"));

    auto boss = spawn("goblin");

    Enemy* target = boss.get();

    enemies.push_back(move(boss));

    cout << "boss: " << target->get_name() << '\n';

    for (const auto& e : enemies)
        e->update();

    cout << "meta: " << target->get_name() << '\n';

    try {
        enemies.push_back(spawn("dragon"));
    }
    catch (const invalid_argument& e) {
        cout << "nepoznat tip: " << e.what() << '\n';
    }
    catch (const exception& e) {
        cout << "nesto nije u redu\n";
    }

    return 0;
}