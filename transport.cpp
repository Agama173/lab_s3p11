#include "transport.h"
#include <iostream>
#include <fstream>
using namespace std;

Transport* loadData(const string& filename, int& size) {
    ifstream file(filename);
    if (!file.is_open()) {
        cout << "Не удалось открыть файл\n";
        size = 0;
        return nullptr;
    }

    size = 0;
    Transport temp;
    while (file >> temp.id >> temp.type >> temp.model >> temp.number 
                >> temp.capacity >> temp.mileage >> temp.fuel) {
        size++;
    }

    file.clear();
    file.seekg(0, ios::beg);

    Transport* arr = new Transport[size];
    for (int i = 0; i < size; i++) {
        file >> arr[i].id >> arr[i].type >> arr[i].model >> arr[i].number
             >> arr[i].capacity >> arr[i].mileage >> arr[i].fuel;
    }

    file.close();
    return arr;
}

void saveData(const string& filename, Transport* arr, int size) {
    ofstream file(filename);
    for (int i = 0; i < size; i++) {
        file << arr[i].id << " "
             << arr[i].type << " "
             << arr[i].model << " "
             << arr[i].number << " "
             << arr[i].capacity << " "
             << arr[i].mileage << " "
             << arr[i].fuel << "\n";
    }
    file.close();
}

void printAll(const Transport* arr, int size) {
    cout << "Список записей:\n";
    for (int i = 0; i < size; i++) {
        cout << i << ") ID: " << arr[i].id
             << " | " << arr[i].type
             << " | " << arr[i].model
             << " | " << arr[i].number
             << " | capacity=" << arr[i].capacity
             << " | mileage=" << arr[i].mileage
             << " | fuel=" << arr[i].fuel << endl;
    }
}

void editRecord(Transport* arr, int size, int index) {
    if (index < 0 || index >= size) {
        cout << "Неверный индекс\n";
        return;
    }

    cout << "Редактирование записи:\n";
    cout << "Новый ID: ";
    cin >> arr[index].id;
    cout << "Новый type: ";
    cin >> arr[index].type;
    cout << "Новая model: ";
    cin >> arr[index].model;
    cout << "Новый number: ";
    cin >> arr[index].number;
    cout << "Новая capacity: ";
    cin >> arr[index].capacity;
    cout << "Новый mileage: ";
    cin >> arr[index].mileage;
    cout << "Новый fuel: ";
    cin >> arr[index].fuel;
}

void addRecord(Transport*& arr, int& size) {
    Transport* newArr = new Transport[size + 1];

    for (int i = 0; i < size; i++)
        newArr[i] = arr[i];

    cout << "Добавление новой записи:\n";
    cin >> newArr[size].id 
        >> newArr[size].type 
        >> newArr[size].model 
        >> newArr[size].number 
        >> newArr[size].capacity 
        >> newArr[size].mileage 
        >> newArr[size].fuel;

    delete[] arr;
    arr = newArr;
    size++;
}

void deleteRecord(Transport*& arr, int& size, int index) {
    if (index < 0 || index >= size) {
        cout << "Неверный индекс\n";
        return;
    }

    Transport* newArr = new Transport[size - 1];
    for (int i = 0, j = 0; i < size; i++) {
        if (i != index) {
            newArr[j++] = arr[i];
        }
    }

    delete[] arr;
    arr = newArr;
    size--;
}

double calcAverageMileage(const Transport* arr, int size) {
    if (size == 0) return 0;

    double sum = 0;
    for (int i = 0; i < size; i++)
        sum += arr[i].mileage;

    return sum / size;
}

