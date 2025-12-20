#include <iostream>

using namespace std;


class BaseDevice 
{
public:
    static int deviceCount;
    int deviceID;

    BaseDevice() 
    {
        deviceID = ++deviceCount; 
        cout << "  (BaseDevice Constructor: Total devices: " << deviceCount << ")\n";
    }

    ~BaseDevice() 
    {
        cout << "  (BaseDevice Destructor: Total devices: " << deviceCount - 1 << ")\n";
        --deviceCount;
    }

    void info() 
    {
        cout << "BaseDevice Info: ID " << deviceID << "\n";
    }
};

int BaseDevice::deviceCount = 0;

class Sensor : virtual public BaseDevice 
{
public:
    Sensor() 
    {
        cout << "    (Sensor Constructor)\n";
    }
    ~Sensor() 
    {
        cout << "    (Sensor Destructor)\n";
    }

    void info() 
    {
        cout << "Sensor Info: I can sense.\n";
    }

    void read() 
    {
        cout << "Sensor: Generic reading...\n";
    }
};

class Communicator : virtual public BaseDevice 
{
public:
    Communicator() 
    {
        cout << "    (Communicator Constructor)\n";
    }
    ~Communicator() 
    {
        cout << "    (Communicator Destructor)\n";
    }

    void info() 
    {
        cout << "Communicator Info: I can communicate.\n";
    }

    void send() 
    {
        cout << "Communicator: Generic sending...\n";
    }
};

// --- SINGLE INHERITANCE EXAMPLES ---

class AnalogSensor : public Sensor 
{
public:
    AnalogSensor() 
    {
        cout << "      (AnalogSensor Constructor)\n";
    }
    ~AnalogSensor() 
    {
        cout << "      (AnalogSensor Destructor)\n";
    }

    void info() 
    {
        cout << "AnalogSensor Info: I am an analog sensor.\n";
    }

    void read() 
    {
        cout << "AnalogSensor: Reading analog value.\n";
    }
};

class DigitalSensor : public Sensor 
{
public:
    DigitalSensor() 
    {
        cout << "      (DigitalSensor Constructor)\n";
    }
    ~DigitalSensor() 
    {
        cout << "      (DigitalSensor Destructor)\n";
    }

    void info() 
    {
        cout << "DigitalSensor Info: I am a digital sensor.\n";
    }
    
    void read() 
    {
        cout << "DigitalSensor: Reading digital value.\n";
    }
};

class WiFiModule : public Communicator 
{
public:
    WiFiModule() 
    {
        cout << "      (WiFiModule Constructor)\n";
    }
    ~WiFiModule() 
    {
        cout << "      (WiFiModule Destructor)\n";
    }
    
    void info() 
    {
        cout << "WiFiModule Info: I send via WiFi.\n";
    }
    
    void send() 
    {
        cout << "WiFiModule: Sending data over WiFi.\n";
    }
};

class BluetoothModule : public Communicator 
{
public:
    BluetoothModule() 
    {
        cout << "      (BluetoothModule Constructor)\n";
    }
    ~BluetoothModule() 
    {
        cout << "      (BluetoothModule Destructor)\n";
    }
    
    void info() 
    {
        cout << "BluetoothModule Info: I send via Bluetooth.\n";
    }
    
    void send() 
    {
        cout << "BluetoothModule: Sending data over Bluetooth.\n";
    }
};


// --- MULTIPLE INHERITANCE EXAMPLE (SOLVING DIAMOND PROBLEM) ---

class SmartSensor : public Sensor, public Communicator 
{
public:
    SmartSensor() 
    {
        cout << "      (SmartSensor Constructor)\n";
    }
    ~SmartSensor() 
    {
        cout << "      (SmartSensor Destructor)\n";
    }

    void info() 
    {
        cout << "SmartSensor Info: I can sense AND communicate.\n";
    }
    
    void read_and_send() 
    {
        cout << "SmartSensor: Starting read_and_send...\n";
        read(); 
        send(); 
        cout << "SmartSensor: ...read_and_send complete.\n";
    }
};

// --- DEMONSTRATING ACCESS SPECIFIERS ---

class PublicDevice : public BaseDevice 
{
};

class ProtectedDevice : protected BaseDevice 
{
public:
    void testAccess() 
    {
        info(); 
        cout << "ProtectedDevice: testAccess() OK.\n";
    }
};

class PrivateDevice : private BaseDevice 
{
public:
    void testAccess() 
    {
        info(); 
        cout << "PrivateDevice: testAccess() OK.\n";
    }
};


int main() 
{
    cout << "--- Program Start ---\n";
    cout << "Current device count: " << BaseDevice::deviceCount << "\n";
    
    cout << "\n--- 1. Creating Concrete Class Objects (Single Inheritance) ---\n";
    
    cout << "\nCreating AnalogSensor...\n";
    AnalogSensor as;
    as.info();
    as.read();

    cout << "\nCreating DigitalSensor...\n";
    DigitalSensor ds;
    ds.info();
    ds.read();

    cout << "\nCreating WiFiModule...\n";
    WiFiModule wm;
    wm.info();
    wm.send();
    
    cout << "\nCreating BluetoothModule...\n";
    BluetoothModule bm;
    bm.info();
    bm.send();

    cout << "\n--- 2. Name Hiding and Ambiguity Resolution ---\n";
    cout << "Calling as.read() (hidden version): ";
    as.read();
    cout << "Calling as.Sensor::read() (explicitly): ";
    as.Sensor::read();

    cout << "\n--- 3. Object Slicing ---\n";
    cout << "Assigning AnalogSensor to a BaseDevice variable...\n";
    BaseDevice slicedDevice = as;
    cout << "Calling info() on the sliced object: ";
    slicedDevice.info(); 

    cout << "\n--- 4. Creating SmartSensor (Multiple Inheritance & Diamond) ---\n";
    cout << "Note the constructor order: Base (virtual) -> Sensor -> Communicator -> SmartSensor\n";
    SmartSensor ss;
    ss.read_and_send();
    
    cout << "\n--- 5. SmartSensor Ambiguity Resolution ---\n";
    cout << "Calling ss.info() (resolved version): ";
    ss.info();
    cout << "Calling ss.Sensor::info() (explicitly): ";
    ss.Sensor::info();
    cout << "Calling ss.Communicator::info() (explicitly): ";
    ss.Communicator::info();
    cout << "Calling ss.BaseDevice::info() (explicitly): ";
    ss.BaseDevice::info(); 
    
    
    cout << "\n--- 6. Demonstrating Inheritance Accessibility ---\n";
    
    cout << "Public inheritance: \n";
    PublicDevice pub;
    pub.info(); 
    
    cout << "\nProtected inheritance: \n";
    ProtectedDevice prot;
    // prot.info(); // COMPILE ERROR! info() is protected.
    cout << "prot.info() is inaccessible from main. Calling prot.testAccess()...\n";
    prot.testAccess(); 

    cout << "\nPrivate inheritance: \n";
    PrivateDevice priv;
    // priv.info(); // COMPILE ERROR! info() is private.
    cout << "priv.info() is inaccessible from main. Calling priv.testAccess()...\n";
    priv.testAccess(); 

    
    cout << "\n--- Exiting main, destructors will be called in reverse order of construction ---\n";
    
    // Final device count will be printed by the last BaseDevice destructor
    return 0;
}

