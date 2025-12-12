#include "FileStorage.h"
#include <fstream>
#include <filesystem>

bool FileStorage::fileExists(const std::string& path) {
    return std::filesystem::exists(path);
}

std::vector<std::string> FileStorage::readLines(const std::string& path) {
    std::vector<std::string> lines;
    std::ifstream file(path);
    
    if (file.is_open()) {
        std::string line;
        while (std::getline(file, line)) {
            lines.push_back(line);
        }
        file.close();
    }
    
    return lines;
}

void FileStorage::writeLines(const std::string& path, const std::vector<std::string>& lines) {
    std::ofstream file(path);
    
    if (file.is_open()) {
        for (const auto& line : lines) {
            file << line << '\n';
        }
        file.close();
    }
}
