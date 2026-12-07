#pragma once

#include <iostream>
#include <filesystem>
#include <fstream>
#include <string>
#include <vector>
#include <algorithm>

namespace utils {
    inline std::string getBinDir() {
      return std::filesystem::path(std::filesystem::canonical("/proc/self/exe").parent_path()); 
    }
    inline std::vector<std::string> readFile(std::string input) {
        std::vector<std::string> vec;
        if (!std::filesystem::exists(input)) {
            std::cout << "File: " << input << " does not exist." << "\n";
            return vec;
        }
        std::ifstream infile(input);
        std::string line;
        while (std::getline(infile, line)) {
            vec.push_back(line);
        }
        return vec;
    }
}
