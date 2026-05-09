#include "TokenType.hpp"
#include <any>
#include <string>

using namespace std;

class Token {
public:
  TokenType type;
  string lexeme;
  any literal;
  int line;

  Token(TokenType type, string lexeme, any literal, int line) {
    this->type = type;
    this->lexeme = lexeme;
    this->literal = literal;
    this->line = line;
  }

  string toString() { return lexeme; }
};