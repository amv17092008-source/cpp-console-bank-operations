#include <iostream>
#include <vector>
#include <windows.h>
#include <clocale>

#include "constants.h"
#include "bank_operation.h"
#include "file_reader.h"

using namespace std;

int main() {
SetConsoleOutputCP(65001);
setlocale(LC_ALL, "Russian");

cout << "Лабораторная №8. Вариант 7: Банковские операции" << endl;
cout << "Выполнила: Махлаёва Алина, группа 26ПИНЖ" << endl;

vector<BankOperation> data;
if (!readDataFromFile("data.txt", data)) {
    return 1;
}

cout << "\nВсе банковские операции:" << endl;
for (const BankOperation& op : data) {
    cout << op.day << "." << op.month << "." << op.year << " "
         << op.hour << ":" << op.minute << ":" << op.second
         << " | " << op.type
         << " | " << op.account
         << " | " << op.sum
         << " | " << op.purpose << endl;
}
return 0;
}
