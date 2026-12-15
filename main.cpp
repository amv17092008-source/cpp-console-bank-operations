#include <iostream>
#include <vector>
#include <string>
#include <iomanip>
#include <windows.h>
#include <clocale>

#include "constants.h"
#include "bank_operation.h"
#include "file_reader.h"

using namespace std;

bool isIncome(const BankOperation& op) {
return op.type == "приход";
}

bool isNovember2021(const BankOperation& op) {
return op.month == 11 && op.year == 2021;
}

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
filtered.clear();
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

return 0;
}
