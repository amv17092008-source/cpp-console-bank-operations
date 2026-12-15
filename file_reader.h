#pragma once

#include <vector>
#include <string>
#include "bank_operation.h"

bool readDataFromFile(const std::string& filename,
                      std::vector<BankOperation>& data);
