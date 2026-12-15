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

cout << "\nВсе банковские операции:" << endl;
for (const BankOperation& op : data) {
    printOperation(op);
}
return 0;
}
