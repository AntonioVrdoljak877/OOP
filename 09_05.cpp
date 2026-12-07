#include <iostream>
#include <stdexcept>
#include <string>
#include <vector>
using namespace std;

struct Position {
    int x;
    int y;

    Position operator+(const Position& p) const {
        return {x + p.x, y + p.y};
    }

    bool operator==(const Position& p) const {
        return x == p.x && y == p.y;
    }
};

enum class Tile {
    Wall,
    Floor,
    Door
};

class Map {
    int width;
    int height;
    vector<Tile> tiles;

    int index(Position p) const {
        if (!contains(p))
            throw out_of_range("pozicija izvan mape");

        return p.y * width + p.x;
    }

public:
    Map(const vector<string>& rows) {
        height = rows.size();
        width = rows.empty() ? 0 : rows[0].size();

        for (const string& row : rows) {
            if ((int)row.size() != width)
                throw invalid_argument(
                    "retci mape nisu jednako dugi"
                );

            for (char c : row) {
                switch (c) {
                    case '#':
                        tiles.push_back(Tile::Wall);
                        break;

                    case '.':
                        tiles.push_back(Tile::Floor);
                        break;

                    case 'D':
                        tiles.push_back(Tile::Door);
                        break;

                    default:
                        throw invalid_argument(
                            "nepoznat znak"
                        );
                }
            }
        }
    }

    int get_width() const {
        return width;
    }

    int get_height() const {
        return height;
    }

    bool contains(Position p) const {
        return p.x >= 0 && p.x < width &&
               p.y >= 0 && p.y < height;
    }

    Tile at(Position p) const {
        return tiles[index(p)];
    }

    void set(Position p, Tile t) {
        tiles[index(p)] = t;
    }

    bool is_walkable(Position p) const {
        return contains(p) && at(p) != Tile::Wall;
    }
};

void print(const Map& map, Position player) {
    for (int y = 0; y < map.get_height(); y++) {
        for (int x = 0; x < map.get_width(); x++) {
            Position p{x, y};

            if (p == player) {
                cout << '@';
            }
            else {
                switch (map.at(p)) {
                    case Tile::Wall:
                        cout << '#';
                        break;

                    case Tile::Floor:
                        cout << '.';
                        break;

                    case Tile::Door:
                        cout << 'D';
                        break;
                }
            }
        }

        cout << '\n';
    }
}

int main() {
    Map map({
        "#######",
        "#.....#",
        "#.###.D",
        "#.....#",
        "#######"
    });

    const Position up{0, -1};
    const Position down{0, 1};
    const Position left{-1, 0};
    const Position right{1, 0};

    Position player{1, 1};

    print(map, player);

    vector<Position> moves = {
        up, left, down, down, right,
        right, right, right, up, right
    };

    for (Position m : moves) {
        Position next = player + m;

        if (map.is_walkable(next))
            player = next;
    }

    cout << "igrac je na (" << player.x
         << ", " << player.y << ")\n";

    map.set({3, 2}, Tile::Floor);

    print(map, player);

    try {
        map.set({7, 2}, Tile::Floor);
    }
    catch (const out_of_range& e) {
        cout << "greska: " << e.what() << '\n';
    }

    try {
        Map bad({"####", "#..", "####"});
    }
    catch (const invalid_argument& e) {
        cout << "greska: " << e.what() << '\n';
    }

    return 0;
}