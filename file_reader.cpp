#include "file_reader.h"
#include "constants.h"

#include <fstream>
#include <sstream>
#include <iostream>
#include <string>

using namespace std;

static string trim(const string& s) {
size_t start = s.find_first_not_of(" \t\r\n");
if (start == string::npos) return "";
size_t end = s.find_last_not_of(" \t\r\n");
return s.substr(start, end - start + 1);
}

static bool parseDate(const string& s, int& d, int& m, int& y) {
char c1, c2;
istringstream iss(s);
if (!(iss >> d >> c1 >> m >> c2 >> y)) return false;
return c1 == '.' && c2 == '.' && d >= 0 && m >= 0 && y >= 0;
}

static bool parseTime(const string& s, int& h, int& min, int& sec) {
char c1, c2;
istringstream iss(s);
if (!(iss >> h >> c1 >> min >> c2 >> sec)) return false;
return c1 == ':' && c2 == ':' && h >= 0 && min >= 0 && sec >= 0;
}

bool readDataFromFile(const string& filename,
vector<BankOperation>& data) {
ifstream fin(filename);
if (!fin.is_open()) {
cerr << "Ошибка: не удалось открыть файл " << filename << endl;
return false;
}

data.clear();
string line;

while (getline(fin, line) && (int)data.size() < MAX_LINES) {
    if ((int)line.size() > MAX_LINE_LENGTH) continue;
    if (trim(line).empty()) continue;

    istringstream iss(line);
    string dateStr, timeStr, type, account, sumStr;

    if (!(iss >> dateStr >> timeStr >> type >> account >> sumStr)) {
        continue;
    }

    string purpose;
    getline(iss, purpose);
    purpose = trim(purpose);

    BankOperation op;
    if (!parseDate(dateStr, op.day, op.month, op.year)) continue;
    if (!parseTime(timeStr, op.hour, op.minute, op.second)) continue;

    try {
        op.sum = stod(sumStr);
    } catch (...) {
        continue;
    }

    if (op.sum < 0) continue;
    if (type != "приход" && type != "расход") continue;

    op.type = type;
    op.account = account;
    op.purpose = purpose;

    data.push_back(op);
}

fin.close();
return true;
}
