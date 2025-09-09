#include <iostream>
#include <string>

using namespace std;

class Car {
private:
    string make;
    string model;
    int year;
    double mileage;
    double fuelLevel; // in percentage (0-100)
    bool isEngineOn;

public:
    // Constructor
    Car(string make, string model, int year) 
        : make(make), model(model), year(year), mileage(0.0), fuelLevel(100.0), isEngineOn(false) {}

    // Getters
    string getMake() const { return make; }
    string getModel() const { return model; }
    int getYear() const { return year; }
    double getMileage() const { return mileage; }
    double getFuelLevel() const { return fuelLevel; }
    bool getEngineStatus() const { return isEngineOn; }

    // Car operations
    void startEngine() {
        if (!isEngineOn) {
            if (fuelLevel > 0) {
                isEngineOn = true;
                cout << "Engine started. Vroom vroom!" << endl;
            } else {
                cout << "Cannot start engine: Out of fuel!" << endl;
            }
        } else {
            cout << "Engine is already running." << endl;
        }
    }

    void stopEngine() {
        if (isEngineOn) {
            isEngineOn = false;
            cout << "Engine stopped." << endl;
        } else {
            cout << "Engine is already off." << endl;
        }
    }

    void drive(double distance) {
        if (!isEngineOn) {
            cout << "Cannot drive: Engine is off!" << endl;
            return;
        }
        
        double fuelConsumed = distance * 0.05; // Assuming 0.05% fuel per km
        if (fuelConsumed > fuelLevel) {
            cout << "Not enough fuel for the trip!" << endl;
            return;
        }
        
        mileage += distance;
        fuelLevel -= fuelConsumed;
        cout << "Drove " << distance << " km. Current mileage: " << mileage << " km" << endl;
    }

    void refuel(double amount) {
        if (amount <= 0) {
            cout << "Invalid fuel amount!" << endl;
            return;
        }
        
        fuelLevel = min(100.0, fuelLevel + amount);
        cout << "Refueled. Current fuel level: " << fuelLevel << "%" << endl;
    }

    void displayInfo() const {
        cout << "\n=== Car Information ===" << endl;
        cout << "Make: " << make << endl;
        cout << "Model: " << model << endl;
        cout << "Year: " << year << endl;
        cout << "Mileage: " << mileage << " km" << endl;
        cout << "Fuel Level: " << fuelLevel << "%" << endl;
        cout << "Engine Status: " << (isEngineOn ? "Running" : "Off") << endl;
    }
};

// Example usage
int main() {
    // Create a car
    Car myCar("Toyota", "Camry", 2022);
    
    // Display initial info
    myCar.displayInfo();
    
    // Test car operations
    myCar.startEngine();
    myCar.drive(50);
    myCar.refuel(20);
    myCar.drive(100);
    myCar.stopEngine();
    myCar.displayInfo();
    
    return 0;
}
