#include <iostream>
using namespace std;

enum class WalkType { NORMAL, NONE };
enum class TalkType { NORMAL, NONE };
enum class FlyType  { NORMAL, NONE };

// --- Walk Strategy ---
class WalkableRobot {
public:
    virtual void walk() = 0;
    virtual ~WalkableRobot() {}
};

class NormalWalk : public WalkableRobot {
public:
    void walk() override {
        cout << "Walking normally..." << endl;
    }
};

class NoWalk : public WalkableRobot {
public:
    void walk() override {
        cout << "Cannot walk." << endl;
    }
};

// --- Talk Strategy ---
class TalkableRobot {
public:
    virtual void talk() = 0;
    virtual ~TalkableRobot() {}
};

class NormalTalk : public TalkableRobot {
public:
    void talk() override {
        cout << "Talking normally..." << endl;
    }
};

class NoTalk : public TalkableRobot {
public:
    void talk() override {
        cout << "Cannot talk." << endl;
    }
};

// --- Fly Strategy ---
class FlyableRobot {
public:
    virtual void fly() = 0;
    virtual ~FlyableRobot() {}
};

class NormalFly : public FlyableRobot {
public:
    void fly() override {
        cout << "Flying normally..." << endl;
    }
};

class NoFly : public FlyableRobot {
public:
    void fly() override {
        cout << "Cannot fly." << endl;
    }
};

class WalkFactory {
public:
    static WalkableRobot* create(WalkType type) {
        if (type == WalkType::NORMAL) return new NormalWalk();
        return new NoWalk();
    }
};

class TalkFactory {
public:
    static TalkableRobot* create(TalkType type) {
        if (type == TalkType::NORMAL) return new NormalTalk();
        return new NoTalk();
    }
};

class FlyFactory {
public:
    static FlyableRobot* create(FlyType type) {
        if (type == FlyType::NORMAL) return new NormalFly();
        return new NoFly();
    }
};

class Robot {
protected:
    WalkableRobot* walkBehavior;
    TalkableRobot* talkBehavior;
    FlyableRobot* flyBehavior;

public:
    Robot(WalkableRobot* w, TalkableRobot* t, FlyableRobot* f)
        : walkBehavior(w), talkBehavior(t), flyBehavior(f) {}

    void walk() { walkBehavior->walk(); }
    void talk() { talkBehavior->talk(); }
    void fly()  { flyBehavior->fly(); }

    virtual void projection() = 0;
};

class CompanionRobot : public Robot {
public:
    CompanionRobot(WalkableRobot* w, TalkableRobot* t, FlyableRobot* f)
        : Robot(w, t, f) {}

    void projection() override {
        cout << "Displaying friendly companion features..." << endl;
    }
};

class WorkerRobot : public Robot {
public:
    WorkerRobot(WalkableRobot* w, TalkableRobot* t, FlyableRobot* f)
        : Robot(w, t, f) {}

    void projection() override {
        cout << "Displaying worker efficiency stats..." << endl;
    }
};

int main() {

    // --- Robot 1 ---
    Robot* robot1 = new CompanionRobot(
        WalkFactory::create(WalkType::NORMAL),
        TalkFactory::create(TalkType::NORMAL),
        FlyFactory::create(FlyType::NONE)
    );

    robot1->walk();
    robot1->talk();
    robot1->fly();
    robot1->projection();

    cout << "--------------------" << endl;

    // --- Robot 2 ---
    Robot* robot2 = new WorkerRobot(
        WalkFactory::create(WalkType::NONE),
        TalkFactory::create(TalkType::NONE),
        FlyFactory::create(FlyType::NORMAL)
    );

    robot2->walk();
    robot2->talk();
    robot2->fly();
    robot2->projection();

    return 0;
}
