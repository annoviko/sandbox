#include <iostream>
#include <fstream>
#include <string>
#include <unordered_map>


std::string read_input() {
    std::fstream stream("input.txt");

    std::string program;
    stream >> program;

    return program;
}


class solution {
    std::string m_code;
    std::unordered_map<char, int> m_pattern;

public:
    solution(const std::string& code) : m_code(code) {
        const std::string seq = "roygbv";
        for (int i = 0; i < seq.size(); i++) {
            m_pattern[seq[i]] = i;
        }
    }

public:
    int execute() {
        int cur_pos = 0;

        for (int i = 0; i < m_code.size(); i++) {
            cur_pos += get_step(cur_pos, m_code[i]);
        }

        return cur_pos;
    }

    int optimize_and_execute() {
        int cur_pos = 0;

        std::unordered_map<char, int> counter;
        for (char waypoint : m_code) {
            counter[waypoint]++;
        }

        char cur_waypoint = -1;
        while (!counter.empty()) {
            if (cur_waypoint == -1) {
                cur_waypoint = find_best_waypoint(cur_pos, counter);
            }

            cur_pos += get_step(cur_pos, cur_waypoint);
            counter[cur_waypoint]--;

            if (counter[cur_waypoint] == 0) {
                counter.erase(cur_waypoint);
                cur_waypoint = -1;
            }
        }

        return cur_pos;
    }

private:
    char find_best_waypoint(int pos, const std::unordered_map<char, int>& counter) {
        int max_step = 0;
        char best_waypoint = 0;

        for (const auto& pair : counter) {
            int step_size = get_step(pos, pair.first);
            if (step_size > max_step) {
                max_step = step_size;
                best_waypoint = pair.first;
            }
        }

        return best_waypoint;
    }

    int get_step(int pos, char waypoint) {
        int rel_pos = pos % m_pattern.size();
        int waypoint_pos = m_pattern[waypoint];

        if (waypoint_pos > rel_pos) {
            return waypoint_pos - rel_pos;
        }
        else {
            return m_pattern.size() - (rel_pos - waypoint_pos);
        }
    }
};


int main() {
    auto program = read_input();

    std::cout << "Distance to travel:         " << solution(program).execute() << std::endl;
    std::cout << "Maximum distance to travel: " << solution(program).optimize_and_execute() << std::endl;

    return 0;
}