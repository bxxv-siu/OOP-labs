#include <iostream>
#include <clocale>
using namespace std;

int main() {
    setlocale(LC_ALL, "Russian");

    const int n = 10;
    double* arr = new double[n];

    for (int i = 0; i < n; i++) {
        arr[i] = (i + 1) * 1.5;
    }

    cout << "Содержимое массива:" << endl;

    for (int i = 0; i < n; i++) {
        cout << "arr[" << i << "] = " << arr[i] << endl;
    }

    cout << "\nАдрес начала массива: " << arr << endl;

    cout << "\nАдреса и расстояния элементов:" << endl;

    for (int i = 0; i < n; i++) {
        cout << "arr[" << i << "]"
            << ", адрес: " << &arr[i]
            << ", расстояние: "
            << (char*)&arr[i] - (char*)arr
            << " байт" << endl;
    }

    delete[] arr;
    arr = nullptr;

    return 0;
}
