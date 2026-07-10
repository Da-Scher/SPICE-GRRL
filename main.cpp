#include <iostream>
#include <fstream>
#include <sstream>
#include "SpiceLexer.hpp"

int main(int argc, char** argv) {
	std::ifstream file(argv[1]);
	if (!file.is_open()) {
		std::cerr << "Failed to open file" << std::endl;
		return 69;
	}
	std::stringstream buffer;
	buffer << file.rdbuf();
	std::string fileContents(buffer.str());
	std::cout << "Source File: " << std::endl << fileContents << std::endl;
	SpiceLexer::SpiceLexer lexer = SpiceLexer::SpiceLexer(fileContents);
	lexer.scanTokens();
	file.close();
	return 0;
}
