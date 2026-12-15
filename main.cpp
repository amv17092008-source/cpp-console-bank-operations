#include <iostream>
#include <vector>
#include <string>
#include <iomanip>
#include <algorithm>
#include <windows.h>
#include <clocale>

#include "constants.h"
#include "bank_operation.h"
#include "file_reader.h"

using namespace std;

// ФИЛЬТРЫ
bool isIncome(const BankOperation& op) {
return op.type == "приход";
}

bool isNovember2021(const BankOperation& op) {
return op.month == 11 && op.year == 2021;
}

// ВЫВОД
void printOperation(const BankOperation& op) {
cout << setfill('0')
<< setw(2) << op.day << "."
<< setw(2) << op.month << "."
<< setw(4) << op.year << " "
<< setw(2) << op.hour << ":"
<< setw(2) << op.minute << ":"
<< setw(2) << op.second
<< setfill(' ')
<< " | " << op.type
<< " | " << op.account
<< " | " << fixed << setprecision(2) << op.sum
<< " | " << op.purpose << endl;
}

void printList(const vector<BankOperation*>& list) {
for (const BankOperation* op : list) {
printOperation(*op);
}
}

// КОМПАРАТОРЫ
// 1. По возрастанию назначения платежа
int cmpPurpose(const BankOperation* a, const BankOperation* b) {
if (a->purpose < b->purpose) return -1;
if (a->purpose > b->purpose) return 1;
return 0;
}

// 2. Счёт по возрастанию, вид по возрастанию, сумма по убыванию
int cmpAccountTypeSum(const BankOperation* a, const BankOperation* b) {
if (a->account != b->account) {
return (a->account < b->account) ? -1 : 1;
}
if (a->type != b->type) {
return (a->type < b->type) ? -1 : 1;
}
if (a->sum > b->sum) return -1;
if (a->sum < b->sum) return 1;
return 0;
}

// СОРТИРОВКИ
// 1. Сортировка выбором
void selectionSort(BankOperation** arr, int n,
int (cmp)(const BankOperation, const BankOperation*)) {
for (int i = 0; i < n - 1; ++i) {
int minIndex = i;
for (int j = i + 1; j < n; ++j) {
if (cmp(arr[j], arr[minIndex]) < 0) {
minIndex = j;
}
}
if (minIndex != i) {
swap(arr[i], arr[minIndex]);
}
}
}

// 2. Быстрая сортировка
void quickSort(BankOperation** arr, int n,
int (cmp)(const BankOperation, const BankOperation*)) {
if (n < 2) return;

int i = 0;
int j = n - 1;
BankOperation* pivot = arr[n / 2];

while (i <= j) {
    while (cmp(arr[i], pivot) < 0) ++i;
    while (cmp(arr[j], pivot) > 0) --j;

    if (i <= j) {
        swap(arr[i], arr[j]);
        ++i;
        --j;
    }
}

if (j > 0) quickSort(arr, j + 1, cmp);
if (i < n) quickSort(arr + i, n - i, cmp);
}

// MAIN
int main() {
SetConsoleOutputCP(65001);
setlocale(LC_ALL, "Russian");

cout << "Группа: 26ПИНЖ" << endl;
cout << "Лабораторная №8. Вариант 7: Банковские операции" << endl;
cout << "Выполнила: Махлаёва Алина" << endl;

vector<BankOperation> data;
if (!readDataFromFile("data.txt", data)) {
    return 1;
}

vector<BankOperation*> filtered;

cout << "\n1. Приходные банковские операции:" << endl;
for (BankOperation& op : data) {
    if (isIncome(op)) filtered.push_back(&op);
}
printList(filtered);

cout << "\n2. Банковские операции за ноябрь 2021 года:" << endl;
filtered.clear();
for (BankOperation& op : data) {
    if (isNovember2021(op)) filtered.push_back(&op);
}
printList(filtered);

int sortChoice = 1;
int cmpChoice = 1;

cout << "\nВыберите метод сортировки:" << endl;
cout << "1 - сортировка выбором" << endl;
cout << "2 - быстрая сортировка" << endl;
cout << "Ваш выбор: ";
cin >> sortChoice;

cout << "\nВыберите критерий сортировки:" << endl;
cout << "1 - по возрастанию назначения платежа" << endl;
cout << "2 - по счёту, виду операции и сумме" << endl;
cout << "Ваш выбор: ";
cin >> cmpChoice;

if (sortChoice < 1 || sortChoice > 2) sortChoice = 1;
if (cmpChoice < 1 || cmpChoice > 2) cmpChoice = 1;

void (*sorters[2])(BankOperation**, int,
    int (*)(const BankOperation*, const BankOperation*)) = {
    selectionSort,
    quickSort
};

int (*comparators[2])(const BankOperation*, const BankOperation*) = {
    cmpPurpose,
    cmpAccountTypeSum
};

filtered.clear();
for (BankOperation& op : data) {
    filtered.push_back(&op);
}

sorters[sortChoice - 1](
    filtered.data(),
    static_cast<int>(filtered.size()),
    comparators[cmpChoice - 1]
);

cout << "\nОтсортированные банковские операции:" << endl;
printList(filtered);

return 0;
}
