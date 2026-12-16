#include <iostream>
#include <string>
#include <vector>
#include <utility>
#ifdef _WIN32
#include <windows.h>
#endif
using namespace std;

class Detail {
protected:
    string name;   
    double mass;    

    Detail(const string& n, double m) : name(n), mass(m) {}
    Detail(const Detail&) = default;
public:
    virtual ~Detail() { cout << "  Удалена деталь: " << name << endl; }

    virtual void info() const {
        cout << "[Деталь]  " << name << ", масса: " << mass << " кг" << endl;
    }


    template <typename T, typename... Args>
    friend void addToStorage(vector<Detail*>& storage, Args&&... args);
};

class Assembly : public Detail {
protected:
    int partsCount; 

    Assembly(const string& n, double m, int cnt) : Detail(n, m), partsCount(cnt) {}
    Assembly(const Assembly&) = default;

public:
    ~Assembly() override { cout << "  Удалена сборка: " << name << endl; }

    void info() const override {
        cout << "[Сборка]  " << name << ", масса: " << mass
            << " кг, деталей в составе: " << partsCount << endl;
    }

    template <typename T, typename... Args>
    friend void addToStorage(vector<Detail*>& storage, Args&&... args);
};

template <typename T, typename... Args>
void addToStorage(vector<Detail*>& storage, Args&&... args) {
    storage.push_back(new T(std::forward<Args>(args)...));
}

int main() {
#ifdef _WIN32
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);
#endif

    vector<Detail*> storage;

    addToStorage<Detail>(storage, "Болт М8", 0.02);
    addToStorage<Detail>(storage, "Шестерня", 0.45);
    addToStorage<Assembly>(storage, "Редуктор", 12.5, 18);
    addToStorage<Detail>(storage, "Вал", 1.8);
    addToStorage<Assembly>(storage, "Шпиндельный узел", 34.2, 47);

    cout << "Содержимое хранилища:" << endl;
    for (const Detail* d : storage)
        d->info();   

    cout << endl << "Освобождение ресурсов:" << endl;
    for (Detail* d : storage)
        delete d;    
    storage.clear();

    return 0;
}
