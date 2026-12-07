#include <algorithm>
#include <iostream>
#include <fstream>
#include <vector>
#include <unordered_map>


struct entry {
    int id = 0;
    int counter = 0;
};


std::vector<int> read_input() {
    std::fstream stream("input.txt");

    std::vector<int> in;
    int value = 0;
    
    while (stream >> value) {
        in.push_back(value);
    }

    return in;
}


class solution {
    std::vector<int> m_ids;

public:
    solution(const std::vector<int>& ids) : m_ids(ids) {}

public:
    std::pair<int, int> most_often_and_least_ids() {
        std::unordered_map<int, int> counter;
        for (const int v : m_ids) {
            counter[v]++;
        }

        std::vector<entry> freq;
        for (const auto& pair : counter) {
            freq.push_back({ pair.first, pair.second });
        }

        std::sort(freq.begin(), freq.end(), [](const entry& l, const entry& r) {
            return l.counter < r.counter; 
        });

        int often = 1, least = 1;
        for (int i = 0; i < 3; i++) {
            often *= freq[freq.size() - 1 - i].id;
            least *= freq[i].id;
        }

        return { often, least };
    }
};


int main() {
    auto ids = read_input();

    const auto ids_freq = solution(ids).most_often_and_least_ids();

    std::cout << "The multiplication of three IDs which appear most often:  " << ids_freq.first << std::endl;
    std::cout << "The multiplication of three IDs which appear least often: " << ids_freq.second << std::endl;

    return 0;
}