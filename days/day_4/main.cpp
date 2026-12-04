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

    std::vector<std::vector<int>> instructions;

    std::string line;
    while(std::getline(file, line)) {
        std::vector<int> row;
        for (char ch : line) {
            row.push_back(ch); 
        }
        instructions.push_back(row);
    }
    file.close();

    int total_instructions = 0;
    for (int i = 0; i < instructions.size(); i++) {
        for (int l = 1; l <= instructions[i].size(); l++) {
            std::vector<char> barcode(l, '?');
            bool valid = true;

            for (int j = 0; j < instructions[i].size(); j++) {
                if (instructions[i][j] != '?') {
                    if (barcode[j % l] == '?') {
                        barcode[j % l] = instructions[i][j];
                    } else if (barcode[j % l] != instructions[i][j]) {
                        valid = false;
                        break; // Length is not valid
                    }
                }
            }
            if (valid) {
                total_instructions += l;
                break; // Next line to avoid longer repeated instructions
            }
        }
    }

    std::cout << "Total instructions: " << total_instructions << std::endl;

    return 0;
}