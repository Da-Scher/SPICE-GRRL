#pragma once
#include <map>
#include <utility>


enum class LiteralKind {
	Null,
	Number,
	String
};

struct Literal {
	LiteralKind kind;
	int number;
	std::string string;

	static Literal null() {
		return {LiteralKind::Null, 0, "NULL"};
	}
	static Literal integer(int number) {
		return {LiteralKind::Number, number, std::to_string(number)};
	}
	static Literal str(std::string string) {
		return {LiteralKind::String, 0, std::move(string)};
	}
};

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
	Literal literal;
	int line;
	int lexemeLength;
	int lexemeOffset;

public:
	SpiceToken(const TokenType type, std::string lexeme, Literal literal, int line, int lexemeLength, int lexemeOffset):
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
