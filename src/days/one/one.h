#pragma once

#include <iostream>
#include <algorithm>
#include <vector>

#include "../../utils/utils.h"

namespace days::one {
    struct resultEntry {
        int count;
        std::string value;
    };

    inline void quickSort(std::vector<resultEntry>& vec, int low, int high) {
        int i = low;
        int j = high;
        auto pivot = vec[(i + j) / 2];
        resultEntry temp;

        while (i <= j)
        {
            while (vec[i].count < pivot.count)
                i++;
            while (vec[j].count > pivot.count)
                j--;
            if (i <= j)
            {
                temp = vec[i];
                vec[i] = vec[j];
                vec[j] = temp;
                i++;
                j--;
            }
        }
        if (j > low)
            quickSort(vec, low, j);
        if (i < high)
            quickSort(vec, i, high);
    }

    inline void exec() {
        std::vector<std::string> vec = utils::readFile(utils::getBinDir() + "/inputs/input-1.txt");
        std::sort(vec.begin(), vec.end());

        std::vector<resultEntry> result;
        std::string prev = vec[0];
        int count = 0;
        for (std::string str : vec) {
            if (str != prev) {
                result.push_back({count, prev});
                count = 0;
                prev = str;
            }
            count++;
        }
        quickSort(result, 0, result.size()-1);
        std::reverse(result.begin(), result.end()); 
        for (size_t idx = 0; idx < 3; idx++) {
            std::cout << result[idx].count << ": " << result[idx].value << "\n";
        }
        std::cout << "Result: " << (
            std::stoi(result[0].value)
            * std::stoi(result[1].value)
            * std::stoi(result[2].value)
        ) << "\n";
    }
}
