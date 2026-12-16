#include <iostream>
#include <vector>
#include <cstdlib>
#include <ctime>
#include <string>
#ifdef _WIN32
#include <windows.h>
#endif	
using namespace std;

class Base {
protected:
    int id;
public:
    Base(int i) : id(i) {}
    virtual ~Base() {}

    virtual void whoAmI() const { cout << "Base,    id = " << id << endl; }
    virtual Base* clone() const { return new Base(*this); }  
};

class Derived : public Base {
    string tag;
public:
    Derived(int i, const string& t) : Base(i), tag(t) {}

    void whoAmI() const override {
        cout << "Derived, id = " << id << ", метка: " << tag << endl;
    }
    Base* clone() const override { return new Derived(*this); }

    void onlyDerived() const { cout << "   -> метод, существующий только в Derived (" << tag << ")" << endl; }
};


void add(const Base& obj, vector<Base*>& storage) {
    storage.push_back(obj.clone());
}

int main() {
#ifdef _WIN32
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);
#endif
    srand(static_cast<unsigned>(time(nullptr)));

    vector<Base*> originals;
    cout << "Создание объектов:" << endl;
    for (int i = 1; i <= 8; i++) {
        int r = rand();
        if (r % 2 == 0) {
            originals.push_back(new Base(i));
            cout << "  r = " << r << " (чётное)   -> Base" << endl;
        }
        else {
            originals.push_back(new Derived(i, "obj" + to_string(i)));
            cout << "  r = " << r << " (нечётное) -> Derived" << endl;
        }
    }

    vector<Base*> storage;
    for (Base* p : originals) add(*p, storage);
    for (Base* p : originals) delete p;
    originals.clear();

    cout << endl << "Объекты в хранилище:" << endl;
    for (Base* p : storage) {
        p->whoAmI();                                  
        if (Derived* d = dynamic_cast<Derived*>(p))    
            d->onlyDerived();
    }


    for (Base* p : storage) delete p;
    storage.clear();
    cout << endl << "Все ресурсы освобождены." << endl;
    return 0;
}
