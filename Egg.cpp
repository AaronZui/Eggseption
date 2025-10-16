#include <iostream>
#include <string>
#include <exception>

using namespace std;

class bad_egg : public exception {
public:
    const char* what() const noexcept override {
        return "This egg is rotten don't eat it";
    }
};

class Egg {
private:
    const string egg_size;
    const string egg_flavor;
public:
    Egg(string s, string f) : egg_size(s), egg_flavor(f) {}
    const string& size() const { return egg_size; }
    const string& flavor() const { return egg_flavor; }
    virtual void eat_egg() const = 0;
    virtual ~Egg() {}
};

class RottenEgg : public Egg {
public:
    RottenEgg(string s, string f) : Egg(s, f) {}
    void eat_egg() const override {
        throw bad_egg();
    }
};

class GoodEgg : public Egg {
public:
    GoodEgg(string s, string f) : Egg(s, f) {}
    void eat_egg() const override {
        cout << "You eat a wonderful " << size() << " egg, the " << flavor() << " taste reminds you of childhood." << endl;
    }
};

class ChocolateEgg : public Egg {
public:
    ChocolateEgg(string s, string f) : Egg(s, f) {}
    void eat_egg() const override {
        cout << "You eat a sweet " << size() << " egg, the " << flavor() << " goes good with it." << endl;
    }
};

class Carton {
private:
    Egg* eggs[12];
    int count;
public:
    Carton() : count(0) {
        for (int i = 0; i < 12; ++i) eggs[i] = nullptr;
    }
    ~Carton() {
        for (int i = 0; i < count; ++i) {
            delete eggs[i];
        }
    }
    bool add_egg(Egg* egg) {
        if (count < 12) {
            eggs[count++] = egg;
            return true;
        } else {
            cout << "Carton is full!\n";
            return false;
        }
    }
    void eat_egg_from_carton() {
        if (count == 0) {
            cout << "Carton is empty." << endl;
            return;
        }
        Egg* egg = eggs[--count];
        eggs[count] = nullptr;
        try {
            egg->eat_egg();
        } catch (const bad_egg& error) {
            cout << "Warning: " << error.what() << "\n";
        }
        delete egg;
    }
};

int main() {
    Carton carton;
    carton.eat_egg_from_carton();
    carton.add_egg(new ChocolateEgg("large", "caramel"));
    carton.add_egg(new GoodEgg("medium", "savory"));
    carton.add_egg(new RottenEgg("small", "rotten"));
    for (int i = 0; i < 3; ++i) {
        carton.eat_egg_from_carton();
    }
    carton.eat_egg_from_carton();
    return 0;
}
