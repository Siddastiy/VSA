#include "commands.h"
#include "platform.h"
#include <map>
#include <fstream>
#include <sstream>
#include <iostream>
#include <filesystem>

std::map<std::string, std::string> loadCommands() {
    if (!std::filesystem::exists("commands.txt")) std::ofstream file("commands.txt");
    std::ifstream file("commands.txt");

    if (!file.is_open()) {
		std::cout << "Can not open file\n";
		return {};
	}

    std::string line;
    
    std::map<std::string, std::string> result;

    while (std::getline(file, line)) {
        std::string word;
        std::string target;
        if (std::istringstream(line) >> word >> target) {
            for (char& c : word) {
                c = tolower(c);
            }
            result[word] = target;
        }
    }
    return result;
}

const auto commands = loadCommands();

bool runCommand(const std::string& text) {
    std::string copy = text;
    for (char& c : copy) {
        c = tolower(c);
    }
    for (const auto& [word, target] : commands) {
        if (copy.find(word) != std::string::npos) {
            return openProgram(target);
        }
    }
    return false;
}