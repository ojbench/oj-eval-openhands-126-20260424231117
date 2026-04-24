/**
 * This is the student's part for Conway's Game of Life Simulator.
 * You need to finish all functions marked with "TODO" label.
 * When submitting, you should hand in THIS header file (i.e. game_of_life.h) to OJ to get correct mark.
 *
 * By the way, you SHOULD NOT try to read or write any extra information to the console.
 * Any attempt to hack the OJ or special judger WILL BE voided (and punished if it causes severe results).
 *
 * This is part of the 1st homework of Class A and 2nd homework of Class B. The workload isn't large.
 * We've also prepared a small visualizer for you. Enjoy coding ~
 */
#pragma once

#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
#include <cctype>

/**
 * Feel free to define/modify variables here.
 */
inline int row = -1, col = -1;
inline std::vector<int> live_cells;

/**
 * This function is called at the beginning of every game.
 * Read the initial map of the game from stdin.
 * The format of the input is written in the problem description.
 */
inline void Initialize() {
    if (!(std::cin >> col >> row)) return;
    live_cells.clear();
    std::string line;
    int r = 0, c = 0;
    int num = 0;
    bool finished = false;
    while (!finished && std::cin >> line) {
        for (int i = 0; i < line.length(); ++i) {
            char ch = line[i];
            if (isdigit(ch)) {
                num = num * 10 + (ch - '0');
            } else if (ch == 'b') {
                int count = (num == 0) ? 1 : num;
                c += count;
                num = 0;
            } else if (ch == 'o') {
                int count = (num == 0) ? 1 : num;
                for (int j = 0; j < count; ++j) {
                    if (r < row && c < col) {
                        live_cells.push_back(r * col + c);
                    }
                    c++;
                }
                num = 0;
            } else if (ch == '$') {
                int count = (num == 0) ? 1 : num;
                r += count;
                c = 0;
                num = 0;
            } else if (ch == '!') {
                finished = true;
                break;
            }
        }
    }
    std::sort(live_cells.begin(), live_cells.end());
    live_cells.erase(std::unique(live_cells.begin(), live_cells.end()), live_cells.end());
}

/**
 * This function is called once in every round of the game.
 * You need to simulate a round of game in this program.
 */
inline void Tick() {
    if (live_cells.empty()) return;
    std::vector<int> all_neighbors;
    all_neighbors.reserve(live_cells.size() * 8);
    for (int id : live_cells) {
        int r = id / col;
        int c = id % col;
        for (int dr = -1; dr <= 1; ++dr) {
            for (int dc = -1; dc <= 1; ++dc) {
                if (dr == 0 && dc == 0) continue;
                int nr = r + dr;
                int nc = c + dc;
                if (nr >= 0 && nr < row && nc >= 0 && nc < col) {
                    all_neighbors.push_back(nr * col + nc);
                }
            }
        }
    }
    std::sort(all_neighbors.begin(), all_neighbors.end());

    std::vector<int> next_live_cells;
    int n = all_neighbors.size();
    for (int i = 0; i < n; ) {
        int j = i;
        while (j < n && all_neighbors[j] == all_neighbors[i]) {
            j++;
        }
        int count = j - i;
        int id = all_neighbors[i];
        bool was_alive = std::binary_search(live_cells.begin(), live_cells.end(), id);
        if (count == 3 || (count == 2 && was_alive)) {
            next_live_cells.push_back(id);
        }
        i = j;
    }
    // Cells with 0 neighbors that were alive will die (count < 2)
    // So we only need to check cells that have at least one neighbor,
    // which are already in all_neighbors.
    
    live_cells = std::move(next_live_cells);
}

/**
 * This function may be called at any time during the game.
 * You need to print the map of the game in a certain format.
 */
inline void PrintGame() {
    std::cout << col << " " << row << std::endl;
    if (live_cells.empty()) {
        std::cout << "!" << std::endl;
        return;
    }
    
    std::sort(live_cells.begin(), live_cells.end());
    
    int last_r = -1;
    int current_idx = 0;
    int n = live_cells.size();
    
    auto output_count = [](int count, char ch) {
        if (count <= 0) return;
        if (count > 1) std::cout << count;
        std::cout << ch;
    };

    for (int r = 0; r < row; ++r) {
        if (current_idx >= n) break;
        
        if (live_cells[current_idx] / col > r) continue;
        
        // We are at row r, and it has live cells.
        if (last_r == -1) {
            if (r > 0) output_count(r, '$');
        } else {
            output_count(r - last_r, '$');
        }
        
        int last_c = -1;
        while (current_idx < n && live_cells[current_idx] / col == r) {
            int c = live_cells[current_idx] % col;
            output_count(c - (last_c + 1), 'b');
            
            int start_c = c;
            while (current_idx < n && live_cells[current_idx] / col == r && live_cells[current_idx] % col == c) {
                current_idx++;
                if (current_idx < n && live_cells[current_idx] / col == r && live_cells[current_idx] % col == c + 1) {
                    c++;
                } else {
                    break;
                }
            }
            output_count(c - start_c + 1, 'o');
            last_c = c;
        }
        last_r = r;
    }
    std::cout << "!" << std::endl;
}

/**
 * This function may be called at any time during the game.
 * You need to return the number of live cells.
 */
inline int GetLiveCell() {
    return live_cells.size();
}