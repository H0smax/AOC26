#include <iostream>
#include <fstream>
#include <vector>
#include <string>

int main(int argc, char* argv[]) {
    if (argc != 2) {
        std::cout << "Wrong arguments. Use main <file.txt>" << std::endl;
        return 1;
    }

    std::ifstream file(argv[1]);
    if (!file) {
        std::cout << "Error: could not read file" << argv[1] << std::endl;
        return 1;
    }

    std::vector<std::vector<int>> trees;

    std::string line;
    while(std::getline(file, line)) {
        std::vector<int> row;
        for (char ch : line) {
            if (ch == '#') {
                row.push_back(1);
            } else if (ch == '.') {
                row.push_back(0);
            } 
        }
        trees.push_back(row);
    }

    file.close();

    int squares = 0;
    for (int i = 0; i < trees.size(); i++) {
        for (int j = 0; j < trees[i].size(); j++) {
            if (trees[i][j] == 0) {
                continue;
            }
    
            for (int index = 1; index < trees[i].size() - j; index++) {
                if (index >= trees.size() - i) {
                    break;
                }
                if (trees[i][j + index] == 1 && trees[i + index][j] == 1 && trees[i + index][j + index] == 1) {
                    squares++;
                }
            }

        }
    }

    std::cout << "Total squares: " << squares << std::endl;
    return 0;
}