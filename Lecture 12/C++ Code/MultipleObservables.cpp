#include <iostream>
#include <vector>
#include <string>
#include <algorithm>

using namespace std;

class IChannel;

// Observer Interface
class ISubscriber {
public:
    virtual void update(IChannel* channel) = 0;
    virtual ~ISubscriber() {}
};

// Observable Interface
class IChannel {
public:
    virtual void subscribe(ISubscriber* subscriber) = 0;
    virtual void unsubscribe(ISubscriber* subscriber) = 0;
    virtual void notifySubscribers() = 0;
    virtual string getVideoData() = 0;
    virtual ~IChannel() {}
};

// Concrete Subject
class Channel : public IChannel {
private:
    vector<ISubscriber*> subscribers;
    string name;
    string latestVideo;

public:
    Channel(const string& name) {
        this->name = name;
    }

    void subscribe(ISubscriber* subscriber) override {
        if (find(subscribers.begin(), subscribers.end(), subscriber) == subscribers.end()) {
            subscribers.push_back(subscriber);
        }
    }

    void unsubscribe(ISubscriber* subscriber) override {
        auto it = find(subscribers.begin(), subscribers.end(), subscriber);
        if (it != subscribers.end()) {
            subscribers.erase(it);
        }
    }

    void notifySubscribers() override {
        for (ISubscriber* sub : subscribers) {
            sub->update(this);   // pass the observable itself
        }
    }

    void uploadVideo(const string& title) {
        latestVideo = title;
        cout << "\n[" << name << " uploaded \"" << title << "\"]\n";
        notifySubscribers();
    }

    string getVideoData() override {
        return "\nCheckout our new Video : " + latestVideo + "\n";
    }
};

// Concrete Observer
class Subscriber : public ISubscriber {
private:
    string name;

public:
    Subscriber(const string& name) {
        this->name = name;
    }

    void update(IChannel* channel) override {
        cout << "Hey " << name << "," << channel->getVideoData();
    }
};

int main() {
    Channel* channel1 = new Channel("CoderArmy");
    Channel* channel2 = new Channel("TechWorld");

    Subscriber* subs1 = new Subscriber("Varun");
    Subscriber* subs2 = new Subscriber("Tarun");

    // Varun subscribes to both channels
    channel1->subscribe(subs1);
    channel2->subscribe(subs1);

    // Tarun subscribes only to CoderArmy
    channel1->subscribe(subs2);

    channel1->uploadVideo("Observer Pattern Tutorial");
    channel2->uploadVideo("Strategy Pattern Tutorial");

    channel1->unsubscribe(subs2);

    channel1->uploadVideo("Decorator Pattern Tutorial");

    return 0;
}
