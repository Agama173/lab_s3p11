#ifndef TRANSPORT_H
#define TRANSPORT_H

#include <string>
using namespace std;

struct Transport {
    int id;
    string type;
    string model;
    string number;
    double capacity;
    double mileage;
    double fuel;
};

Transport* loadData(const string& filename, int& size);
void saveData(const string& filename, Transport* arr, int size);

void printAll(const Transport* arr, int size);
void editRecord(Transport* arr, int size, int index);
void addRecord(Transport*& arr, int& size);
void deleteRecord(Transport*& arr, int& size, int index);

double calcAverageMileage(const Transport* arr, int size);

#endif

