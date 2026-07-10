#pragma once
#include <iostream>
#include <utility>

#include "SpiceToken.hpp"
#include "Literal.h"

namespace SpiceLexer {
	class SpiceLexer {
	private:
		std::string source;
		std::vector<SpiceToken> tokens = {};
		int start = 0;
		int current = 0;
		int line = 1;

		// check if we have reached or surpassed the end.
		bool isAtEnd() const {
			return current >= source.length();
		}

		void scanToken() {
			const char c = advance();
			switch (c) {
				case 'V': addToken(TokenType::SOURCE); break;
				case 'I': addToken(TokenType::SOURCE); break;
				case 'R': addToken(TokenType::COMPONENT); break;
				case '.': matchDot(); break;
				case '*': if (peek() != '\n' && !isAtEnd()) addToken(TokenType::COMMENT); break;
					// Ignore whitespace
				case ' ':
				case '\t':break;
				case '\n': line++; break;
				default:
					if (isNumber(c)) {
						number();
					}
					else {
						std::cerr << "Unexpected token \"" << c << "\" at line " << line << std::endl;
					}
			}
		}

		void matchDot() {
			std::string text = source.substr(start, source.length() - start);
			size_t spacePosition = text.find('\n');
			text = text.substr(0, spacePosition);
			std::cout << text << std::endl;
			if (text == ".END") {
				current += 3;
				addToken(TokenType::END);
			}
			else if (text == ".OP") {
				current += 2;
				addToken(TokenType::DIRECTIVE);
			}
			else {
					std::cerr << "Unexpected token \"" << text << "\"" << std::endl;
					current += text.length();
			}
		}

		char advance() {
			return source[current++];
		}

		char peek() const {
			if (isAtEnd()) return '\0';
			return source[current];
		}

		void addToken(TokenType type) {
			addToken(type, SpiceGrrlLiteral::Literal::null());
		}

		void addToken(const TokenType type, const SpiceGrrlLiteral::Literal& literal) {
			std::string text = source.substr(start, current - start);
			tokens.emplace_back(type, text, literal, line, text.length(), start);
			std::cout << tokens.back().toString();
		}
		bool isNumber(char c) {
			return c >= '0' && c <= '9';
		}

		void number() {
			while (isNumber(peek())) advance();

			addToken(TokenType::NUMBER, SpiceGrrlLiteral::Literal::integer(stoi(source.substr(start, current))));
		}
	public:
		SpiceLexer(std::string source) : source(std::move(source)) {
			std::cout << "SpiceLexer start" << std::endl;
		}

		std::vector<SpiceToken> scanTokens();
	};
}