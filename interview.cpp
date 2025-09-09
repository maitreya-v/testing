#include<bits/stdc++.h>
using namespace std;

class Vehicle{
private:
    string make;
    string model;
    int year;
public:
    Vehicle(string make, string model, int year) : make(make), model(model), year(year){}

    void displayInfo() const {
        cout << "\n=== Vehicle Information ===" << endl;
        cout << "Make: " << make << endl;
        cout << "Model: " << model << endl;
        cout << "Year: " << year << endl;
    }
};

class Bike: public Vehicle{
private:
    string gear;
    int speed;
    void displayInfo() const {
        cout << "\n=== Bike Information ===" << endl;
        cout << "Make: " << make << endl;
        cout << "Model: " << model << endl;
        cout << "Year: " << year << endl;
        cout << "Gear: " << gear << endl;
        cout << "Speed: " << speed << " km/h" << endl;
    }
public:  
    Bike(string make, string model, int year, string gear): Vehicle(make, model, year), gear(gear){
        this->gear = gear;
    }
};

class Car: public Vehicle{
private:
    double mileage;
    double fuelLevel;
    bool isEngineOn;
public: 
    Car(string make, string model, int year): Vehicle(make, model, year){
        mileage = 0.0;
        fuelLevel = 100.0;
        isEngineOn = false;
    }
};

int main(){
    // Vehicle vehicle("", "Camry", 2022);
    // vehicle.displayInfo();
    
    Bike bike("Yamaha", "YZF-R1", 2022, "6-speed");
    // bike.displayInfo();
    
    Car car("Honda", "Civic", 2022);
    // car.displayInfo();
    
    return 0;
}