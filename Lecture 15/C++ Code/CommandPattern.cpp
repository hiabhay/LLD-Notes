// The Command pattern is about putting an action inside its own object so you can pass actions around, store them, and trigger them later without caring who actually does the work.

// Using your code:

// In your program, the idea is that the remote control does not know what a light is or what a fan is. It only knows how to press “some action.” That action is wrapped inside objects like LightCommand and FanCommand. So the remote only talks to Command, not to Light or Fan.

// The “action inside an object” part is done by the Command interface. It says every action must know how to execute and how to undo. This means any real action, no matter what it controls, will look the same from the outside. The remote can press any button and just call execute() or undo() without knowing what is really happening.

// The real work is done by the receivers, which are Light and Fan. They know how to turn on and off, but they don’t know anything about buttons or remotes. They are just simple classes that do real work.

// The command objects, LightCommand and FanCommand, are where the wrapping happens. Each of them holds a pointer to the thing that actually does the work, like a Light or a Fan. When execute() is called, the command simply tells its receiver what to do, like light->on() or fan->on(). When undo() is called, it tells the receiver to do the opposite. So the action is now living inside a command object instead of being called directly.

// The remote controller is the part that triggers actions but does not know what they really are. It stores Command* in its buttons. When you press a button, it does not check if it is a light or a fan. It just calls execute() or undo() on whatever command is stored there. This shows the main idea: the remote is separated from the real work. It only deals with “actions as objects.”

// In main, when you write
// remote->setCommand(0, new LightCommand(livingRoomLight));
// you are saying: “Button 0 will not control a light directly. It will control an action object that knows how to control a light.” The same happens for the fan.

// So the pattern’s meaning in your code is simple: instead of the remote talking directly to lights and fans, every action is first turned into an object. The remote only knows how to run these action objects, and those action objects know how to talk to the real devices. This makes the remote flexible, because you can change what a button does just by giving it a different command object, without changing the remote itself.

#include <iostream>
using namespace std;

// Command Interface
class Command {
public:
    virtual void execute() = 0;
    virtual void undo() = 0;
    virtual ~Command() {}
};

// Receivers
class Light {
public:
    void on()  { 
        cout << "Light is ON" << endl; 
    }
    void off() { 
        cout << "Light is OFF" << endl;
    }
};

class Fan {
public:
    void on()  { 
        cout << "Fan is ON" << endl; 
    }
    void off() { 
        cout << "Fan is OFF" << endl; 
    }
};

// Concrete Command for Light
class LightCommand : public Command {
private:
    Light* light;

public:
    LightCommand(Light* l) { 
        light = l; 
    }

    void execute() { 
        light->on(); 
    }

    void undo() { 
        light->off(); 
    }
};

// Concrete Command for Fan
class FanCommand : public Command {
private:
    Fan* fan;

public:
    FanCommand(Fan* f) { 
        fan = f; 
    }
    void execute() { 
        fan->on(); 
    }
    void undo() { 
        fan->off(); 
    }
};

// Invoker: Remote Controller with static 2D array of 6 buttons (3 rows, 2 cols)
class RemoteController {
private:
    static const int numButtons = 4;
    Command* buttons[numButtons];
    bool buttonPressed[numButtons];

public:
    RemoteController() {
        for (int i = 0; i < numButtons; i++) {
            buttons[i] = nullptr;
            buttonPressed[i] = false;  // false = off, true = on
        }
    }

    void setCommand(int idx, Command* cmd) {
        if (idx >= 0 && idx < numButtons) {
            if (buttons[idx] != nullptr)
                delete buttons[idx];
            buttons[idx] = cmd;
            buttonPressed[idx] = false;
        }
    }

    void pressButton(int idx) {
        if (idx >= 0 && idx < numButtons && buttons[idx] != nullptr) {
            if (buttonPressed[idx] == false) {
                buttons[idx]->execute();
            } else {
                buttons[idx]->undo();
            }
            buttonPressed[idx] = !buttonPressed[idx];
        } else {
            cout << "No command assigned at button " << idx << endl;
        }
    }

    ~RemoteController() {
        for (int i = 0; i < numButtons; i++) {
            if (buttons[i] != NULL)
                delete buttons[i];
        }
    }
};

int main() {

    Light* livingRoomLight = new Light();
    Fan* ceilingFan = new Fan();

    RemoteController* remote = new RemoteController();

    remote->setCommand(0, new LightCommand(livingRoomLight));
    remote->setCommand(1, new FanCommand(ceilingFan));

    // Simulate button presses (toggle behavior)
    cout << "--- Toggling Light Button 0 ---" << endl;
    remote->pressButton(0);  // ON
    remote->pressButton(0);  // OFF

    cout << "--- Toggling Fan Button 1 ---" << endl;
    remote->pressButton(1);  // ON
    remote->pressButton(1);  // OFF

    // Press unassigned button to show default message
    cout << "--- Pressing Unassigned Button 2 ---" << endl;
    remote->pressButton(2);

    // Clean up
    delete remote;
    delete livingRoomLight;
    delete ceilingFan;

    return 0;
}
