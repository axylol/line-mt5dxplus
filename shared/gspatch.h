#pragma once
#include <cstdint>
#include <string>
#include <vector>

bool gspatch(std::vector<uintptr_t> addresses);
bool gspatch_from_file(std::string path);