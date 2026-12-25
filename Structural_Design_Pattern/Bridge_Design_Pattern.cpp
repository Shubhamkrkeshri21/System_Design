
#include <iostream>
using namespace std;

// Implementor
class Device {
public:
    virtual void turnOn() = 0;
    virtual void turnOff() = 0;
    virtual void setVolume(int volume) = 0;

    virtual ~Device() = default;
};

// Concrete Implementor 1
class TV : public Device {
public:
    void turnOn() override {
        cout << "TV is ON" << endl;
    }

    void turnOff() override {
        cout << "TV is OFF" << endl;
    }

    void setVolume(int volume) override {
        cout << "TV volume: " << volume << endl;
    }
};

// Concrete Implementor 2
class Radio : public Device {
public:
    void turnOn() override {
        cout << "Radio is ON" << endl;
    }

    void turnOff() override {
        cout << "Radio is OFF" << endl;
    }

    void setVolume(int volume) override {
        cout << "Radio volume: " << volume << endl;
    }
};

// Abstraction
class RemoteControl {
protected:
    Device& device;

public:
    RemoteControl(Device& device)
        : device(device) {}

    virtual void powerOn() {
        device.turnOn();
    }

    virtual void powerOff() {
        device.turnOff();
    }

    virtual void setVolume(int volume) {
        device.setVolume(volume);
    }

    virtual ~RemoteControl() = default;
};

// Refined Abstraction
class AdvancedRemote : public RemoteControl {
public:
    AdvancedRemote(Device& device)
        : RemoteControl(device) {}

    void mute() {
        device.setVolume(0);
    }
};

int main() {

    TV tv;
    Radio radio;

    // Basic remote controlling TV
    RemoteControl tvRemote(tv);

    tvRemote.powerOn();
    tvRemote.setVolume(30);
    tvRemote.powerOff();

    cout << "\n-------------------\n";

    // Advanced remote controlling Radio
    AdvancedRemote radioRemote(radio);

    radioRemote.powerOn();
    radioRemote.setVolume(50);
    radioRemote.mute();
    radioRemote.powerOff();

    return 0;
}
