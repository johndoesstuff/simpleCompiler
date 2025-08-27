#include <iostream>
#include <string>
#include <vector>
#include <unordered_set>
#include <cctype>

enum class TokenType {
	Identifier, Number, Keyword, Type, Assign, Semicolon, EndOfFile, Comment, Invalid
};

struct Token {
	TokenType type;
	std::string lexeme;
};

class Lexer {
public:
	Lexer(const std::string& src) : input(src), pos(0) {}

	Token nextToken() {
		skipWhitespace();

		if (pos >= input.size()) {
			return {TokenType::EndOfFile, ""};
		}

		char c = advance();

		// Identifier or keyword/type
		if (std::isalpha(c) || c == '_') {
			std::string word;
			word.push_back(c);
			while (pos < input.size() && (std::isalnum(peek()) || peek() == '_')) {
				word.push_back(advance());
			}
			if (keywords.count(word)) return {TokenType::Keyword, word};
			if (types.count(word)) return {TokenType::Type, word};
			return {TokenType::Identifier, word};
		}

		// Number
		if (std::isdigit(c)) {
			std::string num;
			num.push_back(c);
			while (pos < input.size() && std::isdigit(peek())) {
				num.push_back(advance());
			}
			return {TokenType::Number, num};
		}

		// Special
		switch (c) {
			case '/':
				// Comments
				if (peek() == '/') {
					while (pos < input.size() && peek() != '\n') advance();
					return {TokenType::Comment, ""};
				} else {
					syntaxError();
					return {TokenType::Invalid, ""};
				}
			case '=':
				advance();
				return {TokenType::Assign, "="};
			case ';':
				advance();
				return {TokenType::Semicolon, ";"};
		}

		// No token matches
		syntaxError();
		return {TokenType::Invalid, ""};
	}

private:
	const std::string& input;
	size_t pos;

	char peek() const { return input[pos]; }
	char advance() { return input[pos++]; }

	void skipWhitespace() {
		while (pos < input.size() && std::isspace(peek())) pos++;
	}

	void syntaxError() {
		std::cerr << "Unexpected character: " << peek() << "\n";
	}

	static inline const std::unordered_set<std::string> keywords{
		"if", "else", "return", "while"
	};

	static inline const std::unordered_set<std::string> types{
		"i1","u1","i8","u8","i16","u16","i32","u32","i64","u64"
	};
};

int main() {
	std::string input = "u8 x = 4; return x;";
	Lexer lexer(input);

	while (true) {
		Token tok = lexer.nextToken();
		if (tok.type == TokenType::EndOfFile) break;
		std::cout << "Token(" << (int)tok.type << ", '" << tok.lexeme << "')\n";
	}
}
