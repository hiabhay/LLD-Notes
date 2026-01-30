#include <bits/stdc++.h>
using namespace std;

class Singleton {
private:
    Singleton() {
        cout << "Singleton instance created\n";
    }

    // Delete copy constructor and assignment operator
    Singleton(const Singleton&) = delete;
    Singleton& operator=(const Singleton&) = delete;

public:
    // Static access method
    static Singleton& getInstance() {
        static Singleton instance;  // Thread-safe since C++11
        return instance;
    }

    void doSomething() {
        cout << "Doing something...\n";
    }
};

int main() {
    Singleton& s1 = Singleton::getInstance();
    Singleton& s2 = Singleton::getInstance();

    s1.doSomething();

    cout << (&s1 == &s2) << endl;  // prints 1 (true)

    return 0;
}
