#include <iostream>
#include <string>
#include <windows.h>   
using namespace std;

class publication {
private:
    string title;   // название
    float price;    // цена
public:
    void getdata() {
        cout << "Введите название: ";
        getline(cin, title);
        cout << "Введите цену: ";
        cin >> price;
    }
    void putdata() {
        cout << "Название: " << title << endl;
        cout << "Цена: " << price << endl;
    }
};

class sales {
private:
    float money[3];   // продажи за 3 месяца
public:
    void getdata() {
        for (int i = 0; i < 3; i++) {
            cout << "Продажи за месяц " << i + 1 << ": ";
            cin >> money[i];
        }
    }
    void putdata() {
        for (int i = 0; i < 3; i++) {
            cout << "Продажи за месяц " << i + 1 << ": " << money[i] << endl;
        }
    }
};

// наследует publication и sales
class book : public publication, public sales {
private:
    int pages;   // количество страниц
public:
    void getdata() {
        publication::getdata();
        cout << "Введите количество страниц: ";
        cin >> pages;
        sales::getdata();
        cin.ignore(1000, '\n');   
    }
    void putdata() {
        publication::putdata();
        cout << "Страниц: " << pages << endl;
        sales::putdata();
    }
};

// наследует publication и sales
class type : public publication, public sales {
private:
    float time;   // время записи в минутах
public:
    void getdata() {
        publication::getdata();
        cout << "Введите время записи (мин): ";
        cin >> time;
        sales::getdata();
        cin.ignore(1000, '\n');
    }
    void putdata() {
        publication::putdata();
        cout << "Время записи: " << time << " мин" << endl;
        sales::putdata();
    }
};

int main() {
    SetConsoleCP(1251);         
    SetConsoleOutputCP(1251);    

    book b;
    type t;

    cout << "[ Ввод данных о книге ]" << endl;
    b.getdata();

    cout << endl << "[ Ввод данных об аудиокниге ]" << endl;
    t.getdata();

    cout << endl << "[ Данные о книге ]" << endl;
    b.putdata();

    cout << endl << "[ Данные об аудиокниге ]" << endl;
    t.putdata();

    return 0;
}
