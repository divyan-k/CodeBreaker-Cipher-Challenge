#pragma once
#include <string>
#include <vector>

class FileStorage {
public:
    static bool fileExists(const std::string& path);
    static std::vector<std::string> readLines(const std::string& path);
    static void writeLines(const std::string& path, const std::vector<std::string>& lines);
};
