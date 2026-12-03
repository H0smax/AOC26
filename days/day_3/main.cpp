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

    std::cout << "Total squares phase one: " << squares << std::endl;
    
    squares = 0;
    for (int i = 0; i < trees.size(); i++) {
        for (int j = 0; j < trees[i].size(); j++) {
            if (trees[i][j] == 0) {
                continue;
            }
            for (int distance = 1; distance < trees.size(); distance++) {
                if (i + distance >= trees.size() || j + distance >= trees[i].size()) {
                    break;
                }

                
                for (int rotation = 0; rotation < trees[i].size(); rotation++) {
                    if (j - rotation < 0 || i + distance + rotation >= trees.size()) {
                        continue;
                    }
                    std::vector<std::vector<int>> visualization = trees;
                    visualization[i][j] = 3;
                    bool squared = true;
                    if (trees[i + rotation][j + distance] == 1) {
                        visualization[i + rotation][j + distance] = 3;
                    } else {
                        visualization[i + rotation][j + distance] = 2;
                        squared = false;
                    }

                    if (trees[i + distance][j - rotation] == 1) {
                        visualization[i + distance][j - rotation] = 3;
                    } else {
                        visualization[i + distance][j - rotation] = 2;
                        squared = false;
                    }

                    if (trees[i + distance + rotation][j + distance - rotation] == 1) {
                        visualization[i + distance + rotation][j + distance - rotation] = 3;
                    } else {
                        visualization[i + distance + rotation][j + distance - rotation] = 2;
                        squared = false;
                    }

                    if (squared) squares++;
                    
                    for (int a = 0; a < visualization.size(); a++) {
                        for (int b = 0; b < visualization.size(); b++) {
                            switch (visualization[a][b]) {
                                case 0:
                                    std::cout << "\033[30m"  << ".";
                                    break; // Ground
                                case 1:
                                    std::cout << "\033[37m"  << "#";
                                    break; // Tree not handled
                                case 2:
                                    std::cout << "\033[31m"  << "X";
                                    break; // Wrong
                                case 3:
                                    std::cout << "\033[32m"  << "#";
                                    break; // Correct
                            }
                        }
                        std::cout << std::endl;
                    }
                    std::cout << "\033[0m" << std::endl;
                }
            }

        }
    }

    std::cout << "Total squares phase two: " << squares << std::endl;

    return 0;
}