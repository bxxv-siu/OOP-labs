#if defined(_MSC_VER) && defined(_DEBUG)
#define _CRTDBG_MAP_ALLOC
#include <stdlib.h>
#include <crtdbg.h>
#endif
#include <iostream>
#include <string>
#include <stdexcept>
#include <sstream>
#ifdef _WIN32
#include <windows.h>
#endif

using namespace std;

string num(double v) {
    ostringstream os;
    os << v;
    return os.str();
}

class Vehicle {
protected:
    string model;
    int maxSpeed;
public:
    Vehicle(const string& m, int speed) : model(m), maxSpeed(speed) {}
    virtual ~Vehicle() { cout << "  Удалено: " << model << endl; }
    virtual void info() const = 0;
};

class Bicycle : public Vehicle {
    int gears;
public:
    Bicycle(const string& m, int speed, int g) : Vehicle(m, speed), gears(g) {}
    void info() const override {
        cout << "[Велосипед] " << model << ", макс. скорость: " << maxSpeed
            << " км/ч, передач: " << gears << endl;
    }
};

class Car : public Vehicle {
    int seats;
public:
    Car(const string& m, int speed, int s) : Vehicle(m, speed), seats(s) {}
    void info() const override {
        cout << "[Автомобиль] " << model << ", макс. скорость: " << maxSpeed
            << " км/ч, мест: " << seats << endl;
    }
};

class Truck : public Vehicle {
    double capacity;   
    double cargo;      
public:
    Truck(const string& m, int speed, double cap) : Vehicle(m, speed), capacity(cap), cargo(0) {}
    void load(double tons) {
        if (cargo + tons > capacity)
            throw range_error("Перегруз: " + model + " не вместит ещё " + num(tons)
                + " т (грузоподъёмность " + num(capacity) + " т)");
        cargo += tons;
    }
    void info() const override {
        cout << "[Грузовик] " << model << ", макс. скорость: " << maxSpeed
            << " км/ч, груз: " << cargo << "/" << capacity << " т" << endl;
    }
};

class Driver {
    string name;
    int age;
public:
    Driver(const string& n, int a) : name(n), age(a) {}
    ~Driver() { cout << "  Удалён водитель: " << name << endl; }
    void info() const { cout << "[Водитель] " << name << ", возраст: " << age << endl; }
};


template <typename T>
class Storage {
    T** items;
    int count;
    int capacity;
public:
    explicit Storage(int cap) : items(new T* [cap]), count(0), capacity(cap) {}

    ~Storage() {
        for (int i = 0; i < count; i++) delete items[i];
        delete[] items;
    }

    Storage(const Storage&) = delete;
    Storage& operator=(const Storage&) = delete;


    void add(T* obj) {
        if (count >= capacity)
            throw range_error("Хранилище заполнено (ёмкость " + to_string(capacity) + ")");
        items[count++] = obj;
    }

    int size() const { return count; }

    T& operator[](int index) {
        if (index < 0 || index >= count)
            throw out_of_range("Недопустимый индекс " + to_string(index)
                + " (размер хранилища " + to_string(count) + ")");
        return *items[index];
    }

    const T& operator[](int index) const {
        if (index < 0 || index >= count)
            throw out_of_range("Недопустимый индекс " + to_string(index)
                + " (размер хранилища " + to_string(count) + ")");
        return *items[index];
    }
};

void run() {
    cout << "=== Storage<Vehicle> ===" << endl;
    Storage<Vehicle> vehicles(4);
    vehicles.add(new Bicycle("Stels Navigator", 35, 21));
    vehicles.add(new Car("Toyota Camry", 210, 5));
    vehicles.add(new Truck("КамАЗ-5320", 90, 8.0));
    vehicles.add(new Car("Lada Vesta", 180, 5));
    for (int i = 0; i < vehicles.size(); i++)
        vehicles[i].info();

    cout << endl << "=== Storage<Driver> ===" << endl;
    Storage<Driver> drivers(3);
    drivers.add(new Driver("Иванов И.И.", 34));
    drivers.add(new Driver("Петров П.П.", 45));
    for (int i = 0; i < drivers.size(); i++)
        drivers[i].info();

    cout << endl << "=== Обращение по несуществующему индексу ===" << endl;
    try {
        vehicles[10].info();
    }
    catch (const out_of_range& e) {
        cout << "Исключение out_of_range: " << e.what() << endl;
    }
    try {
        drivers[-1].info();
    }
    catch (const out_of_range& e) {
        cout << "Исключение out_of_range: " << e.what() << endl;
    }

    cout << endl << "=== Дополнительное задание: range_error ===" << endl;
   
    try {
        Truck* truck = dynamic_cast<Truck*>(&vehicles[2]);
        truck->load(5.0);
        truck->info();
        truck->load(4.5);             
        truck->info();
    }
    catch (const range_error& e) {
        cout << "Исключение range_error: " << e.what() << endl;
    }

    Vehicle* extra = new Bicycle("Forward Altair", 30, 18);
    try {
        vehicles.add(extra);           
    }
    catch (const range_error& e) {
        cout << "Исключение range_error: " << e.what() << endl;
        delete extra;                  
    }

    cout << endl << "=== Освобождение памяти ===" << endl;
}   

int main() {
#ifdef _WIN32
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);
#endif
#if defined(_MSC_VER) && defined(_DEBUG)
    _CrtSetReportMode(_CRT_WARN, _CRTDBG_MODE_FILE);   // отчёт об утечках – в консоль
    _CrtSetReportFile(_CRT_WARN, _CRTDBG_FILE_STDOUT);
#endif
    run();
#if defined(_MSC_VER) && defined(_DEBUG)
    if (_CrtDumpMemoryLeaks())         // проверка утечек памяти
        cout << "Обнаружены утечки памяти!" << endl;
    else
        cout << "Утечек памяти нет." << endl;
#endif
    cout << "Работа программы завершена." << endl;
    return 0;
}
