#include <algorithm>
#include <array>
#include <iostream>
#include <fstream>
#include <set>
#include <string>
#include <vector>


std::vector<std::string> read_input() {
    std::fstream stream("input.txt");

    std::vector<std::string> field;
    for (std::string line; std::getline(stream, line);) {
        field.push_back(line);
    }

    return field;
}


class solution {
private:
    std::vector<std::string> m_field;

public:
    solution(const std::vector<std::string>& field) : m_field(field) {}

public:
    int count(bool with_rotation) {
        int counter = 0;

        for (int i = 0; i < m_field.size(); i++) {
            for (int j = 0; j < m_field[0].size(); j++) {
                if (m_field[i][j] == '#') {
                    if (!with_rotation) {
                        counter += count_squares(i, j);
                    }
                    else {
                        counter += count_squares_with_rotation(i, j);
                    }
                }
            }
        }

        return counter;
    }

private:
    int count_squares(int r, int c) {
        int counter = 0;
        int max_side = std::min(m_field.size() - r, m_field[0].size() - c);
        for (int i = 1; i < max_side; i++) {
            if (m_field[r][c + i] == '#' && m_field[r + i][c] == '#' && m_field[r + i][c + i] == '#') {
                counter++;
            }
        }

        return counter;
    }

    int count_squares_with_rotation(int r, int c) {
        using Point = std::pair<int, int>;
        using Corners = std::array<Point, 4>;

        const int rows = static_cast<int>(m_field.size());
        const int cols = static_cast<int>(m_field[0].size());

        std::set<Corners> found;

        auto is_marked = [&](const Point& p) {
            const auto [row, col] = p;

            return (row >= 0 && row < rows) && (col >= 0 && col < cols) && (m_field[row][col] == '#');
        };

        for (int dr = -(rows - 1); dr <= rows - 1; dr++) {
            for (int dc = -(cols - 1); dc <= cols - 1; dc++) {
                if (dr == 0 && dc == 0) {
                    continue;
                }

                for (int sign : {-1, 1}) {
                    const int wr = -sign * dc;
                    const int wc = sign * dr;

                    Corners corners{ {
                        {r, c},
                        {r + dr,      c + dc},
                        {r + wr,      c + wc},
                        {r + dr + wr, c + dc + wc}
                    } };

                    if (!std::all_of(corners.begin(), corners.end(), is_marked)) {
                        continue;
                    }

                    std::sort(corners.begin(), corners.end());

                    if (corners.front() != Point{ r, c }) {
                        continue;
                    }

                    found.insert(corners);
                }
            }
        }

        return found.size();
    }
};



int main() {
    auto field = read_input();

    std::cout << "The number of squares: " << solution(field).count(false) << std::endl;
    std::cout << "The number of squares: " << solution(field).count(true) << std::endl;

    return 0;
}