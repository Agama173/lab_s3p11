#include <iostream>
#include "transport.h"
#include <clocale>
using namespace std;

int main() {
    setlocale(LC_ALL, "");

    string filename;
    cout << "Введите имя файла для загрузки: ";
    cin >> filename;

    int size = 0;
    Transport* arr = loadData(filename, size);

    if (!arr) return 0;

    int choice;

    do {
        cout << "\nМеню:\n";
        cout << "1. Показать все записи\n";
        cout << "2. Редактировать запись\n";
        cout << "3. Добавить запись\n";
        cout << "4. Удалить запись\n";
        cout << "5. Вычислить средний пробег\n";
        cout << "6. Сохранить в новый файл\n";
        cout << "0. Выход\n";
        cout << "Выбор: ";
        cin >> choice;

        if (choice == 1) printAll(arr, size);
        else if (choice == 2) {
            int index;
            cout << "Введите индекс записи: ";
            cin >> index;
            editRecord(arr, size, index);
        } 
        else if (choice == 3) addRecord(arr, size);
        else if (choice == 4) {
            int index;
            cout << "Введите индекс записи: ";
            cin >> index;
            deleteRecord(arr, size, index);
        }
        else if (choice == 5) {
            cout << "Средний пробег: "
                 << calcAverageMileage(arr, size) << endl;
        }
        else if (choice == 6) {
            string out;
            cout << "Введите имя нового файла: ";
            cin >> out;
            saveData(out, arr, size);
            cout << "Сохранено.\n";
        }

    } while (choice != 0);

    delete[] arr;

    return 0;
}

