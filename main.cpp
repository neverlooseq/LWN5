#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <deque>
#include <set>
#include <unordered_set>
#include <algorithm>
#include <iterator>
#include <utility>

using namespace std;

class Credit {
    string name;
    double price;
    string type;
    float percent;

public:
    Credit() : name(""), price(0), type(""), percent(0) {}

    Credit(const Credit &other)
        : name(other.name), price(other.price),
          type(other.type), percent(other.percent) {}

    Credit(Credit &&other)
        : name(move(other.name)), price(other.price),
          type(move(other.type)), percent(other.percent) {}

    Credit &operator=(Credit &&other) {
        if (this != &other) {
            name = move(other.name);
            price = other.price;
            type = move(other.type);
            percent = other.percent;
        }
        return *this;
    }

    Credit &operator=(const Credit &other) {
        if (this != &other) {
            name = other.name;
            price = other.price;
            type = other.type;
            percent = other.percent;
        }
        return *this;
    }

    Credit(string name, double price, string type, float percent)
        : name(name), price(price), type(type), percent(percent) {}

    // геттеры для хеширования
    string getName()    const { return name; }
    double getPrice()   const { return price; }
    string getType()    const { return type; }
    float  getPercent() const { return percent; }

    friend ostream &operator<<(ostream &out, const Credit &other) {
        out << other.name << " " << other.price << " "
            << other.type << " " << other.percent;
        return out;
    }

    bool operator<(const Credit& other) const {
        return this->percent < other.percent;
    }

    bool operator==(const Credit& other) const {
        return name == other.name && price == other.price &&
               type == other.type && percent == other.percent;
    }
};

namespace std {
    template <>
    struct hash<Credit> {
        size_t operator()(const Credit& c) const {
            size_t h1 = hash<string>()(c.getName());
            size_t h2 = hash<double>()(c.getPrice());
            size_t h3 = hash<string>()(c.getType());
            size_t h4 = hash<float>()(c.getPercent());
            return h1 ^ (h2 << 1) ^ (h3 << 2) ^ (h4 << 3);
        }
    };
}

int main() {
    ifstream fin("input.txt");
    if (!fin) { cout << "Ошибка открытия input.txt"; return 0; }

    string name, type;
    double price;
    float percent;
    vector<Credit> credits;

    while (fin >> name >> price >> type >> percent) {
        credits.emplace_back(name, price, type, percent);
    }

    deque<Credit> credits_deque;
    copy(credits.begin(), credits.end(), back_inserter(credits_deque));
    sort(credits.begin(), credits.end());


    set<Credit> credits_set(credits.begin(), credits.end());
    unordered_set<Credit> credits_uset(credits.begin(), credits.end());

    ofstream fout("output.txt");
    if (!fout) { cout << "Ошибка открытия output.txt"; return 0; }

    fout << "\nИсходные кредиты\n";
    for (const auto& c : credits_deque) fout << c << endl;

    fout << "\nОтсортированные vector\n";
    for (const auto& c : credits) fout << c << endl;

    fout << "\nСкопированные deque\n";
    for (const auto& c : credits_deque) fout << c << endl;

    fout << "\nset по процентам\n";
    for (const auto& c : credits_set) fout << c << endl;

    fout << "\nunordered_set\n";
    for (const auto& c : credits_uset) fout << c << endl;

    return 0;
}
