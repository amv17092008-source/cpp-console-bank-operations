#pragma once

#include <string>

struct BankOperation {
int day, month, year;
int hour, minute, second;

std::string type;     // "приход" или "расход"
std::string account;  // номер счёта
double sum;           // сумма операции
std::string purpose;  // назначение платежа
};
