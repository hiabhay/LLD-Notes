#include <bits/stdc++.h>
using namespace std;

class Weapon {
public:
    virtual void use() = 0;
    virtual ~Weapon() {}
};

class Skill {
public:
    virtual void activate() = 0;
    virtual ~Skill() {}
};

class Vehicle {
public:
    virtual void drive() = 0;
    virtual ~Vehicle() {}
};

class Sword : public Weapon {
public:
    void use() override { cout << "Swinging sword\n"; }
};

class MagicSpell : public Skill {
public:
    void activate() override { cout << "Casting spell\n"; }
};

class Dragon : public Vehicle {
public:
    void drive() override { cout << "Flying dragon\n"; }
};

class LaserGun : public Weapon {
public:
    void use() override { cout << "Firing laser\n"; }
};

class PlasmaSkill : public Skill {
public:
    void activate() override { cout << "Plasma burst\n"; }
};

class Spaceship : public Vehicle {
public:
    void drive() override { cout << "Flying spaceship\n"; }
};

class GameFactory {
public:
    virtual Weapon*  createWeapon()  = 0;
    virtual Skill*   createSkill()   = 0;
    virtual Vehicle* createVehicle() = 0;
    virtual ~GameFactory() {}
};

class FantasyFactory : public GameFactory {
public:
    Weapon* createWeapon() override { return new Sword(); }
    Skill* createSkill() override { return new MagicSpell(); }
    Vehicle* createVehicle() override { return new Dragon(); }
};

class SciFiFactory : public GameFactory {
public:
    Weapon* createWeapon() override { return new LaserGun(); }
    Skill* createSkill() override { return new PlasmaSkill(); }
    Vehicle* createVehicle() override { return new Spaceship(); }
};

int main(){
    GameFactory* factory = new FantasyFactory();

    Weapon* w = factory->createWeapon();
    Skill*  s = factory->createSkill();
    Vehicle* v = factory->createVehicle();

    w->use();
    s->activate();
    v->drive();

}