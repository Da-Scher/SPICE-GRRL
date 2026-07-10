#pragma once
#include <map>
#include <utility>
#include <string>
#include "Literal.h"

enum TokenType {
	
	// Single Character Tokens
	DOT, 
	
	// Literals
	SOURCE, COMPONENT, NUMBER,

	// Directives
	DIRECTIVE,

	// Others
	COMMENT, END
};

class SpiceToken {
private:
	TokenType type;
	std::string lexeme;
	SpiceGrrlLiteral::Literal literal;
	int line;
	int lexemeLength;
	int lexemeOffset;

public:
	SpiceToken(const TokenType type, std::string lexeme, SpiceGrrlLiteral::Literal literal, int line, int lexemeLength, int lexemeOffset):
		type(type), lexeme(std::move(lexeme)), literal(std::move(literal)), line(line), lexemeLength(lexemeLength), lexemeOffset(lexemeOffset)
		{};
	
	// Returns the lexeme with prepended TokenType without a newline at the end.
	std::string toString() const {
		std::map<TokenType, std::string> TokenTypeToString = {
			{DOT, "DOT"}, {SOURCE, "SOURCE"}, {COMPONENT, "COMPONENT"}, {NUMBER, "NUMBER"},
			{DIRECTIVE, "DIRECTIVE"}, {COMMENT, "COMMENT"}, {END, "END"}
		};
		return "TokenType: " + TokenTypeToString[type] + "\nLexeme: " + lexeme + "\nLiteral: " + literal.string + "\n";
	}
};
