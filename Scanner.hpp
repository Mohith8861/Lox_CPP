#include "Token.hpp"
#include <iostream>
#include <map>
#include <string>
#include <vector>

using namespace std;

class Scanner {
private:
  vector<Token> tokens;
  string source;
  int start = 0;
  int current = 0;
  int line = 1;
  map<string, TokenType> keywords;

public:
  Scanner(const string &source) {
    this->source = source;
    keywords["and"] = AND;
    keywords["class"] = CLASS;
    keywords["else"] = ELSE;
    keywords["false"] = FALSE;
    keywords["for"] = FOR;
    keywords["fun"] = FUN;
    keywords["if"] = IF;
    keywords["nil"] = NIL;
    keywords["or"] = OR;
    keywords["print"] = PRINT;
    keywords["return"] = RETURN;
    keywords["super"] = SUPER;
    keywords["this"] = THIS;
    keywords["true"] = TRUE;
    keywords["var"] = VAR;
    keywords["while"] = WHILE;
  };

  void report(int line, string where, string message) {
    cout << "[line " << line << "] Error" << where << ": " << message << endl;
  }

  void error(int line, string message) { report(line, "", message); }

  vector<Token> scanTokens() {
    while (!isAtEnd()) {
      start = current;
      scanToken();
    }
    this->tokens.push_back(Token(EOF_TOKEN, "", NULL, line));
    return this->tokens;
  }

  void addToken(TokenType type) { addToken(type, NULL); }

  void addToken(TokenType type, any literal) {
    string text = source.substr(start, current - start);
    tokens.push_back(Token(type, text, literal, line));
  }

  void scanToken() {
    char c = advance();
    switch (c) {
    case '(':
      addToken(LEFT_PAREN);
      break;
    case ')':
      addToken(RIGHT_PAREN);
      break;
    case '{':
      addToken(LEFT_BRACE);
      break;
    case '}':
      addToken(RIGHT_BRACE);
      break;
    case ',':
      addToken(COMMA);
      break;
    case '.':
      addToken(DOT);
      break;
    case '-':
      addToken(MINUS);
      break;
    case '+':
      addToken(PLUS);
      break;
    case ';':
      addToken(SEMICOLON);
      break;
    case '*':
      addToken(STAR);
      break;
    case '!':
      addToken(match('=') ? BANG_EQUAL : BANG);
      break;
    case '<':
      addToken(match('=') ? LESS_EQUAL : LESS);
      break;
    case '>':
      addToken(match('=') ? GREATER_EQUAL : GREATER);
      break;
    case '/':
      if (match('/')) {
        while (peek() != '\n' && !isAtEnd())
          advance();
      } else {
        addToken(SLASH);
      }
      break;

    case ' ':
    case '\r':
    case '\t':
      break;
    case '\n':
      line++;
      break;
    case '"':
      String();
      break;
    case 'o':
      if (match('r')) {
        addToken(OR);
      }
      break;
    case '=':
      addToken(match('=') ? EQUAL_EQUAL : EQUAL);
      break;
    default:
      if (isDigit(c)) {
        number();
      } else if (isAlpha(c)) {
        identifier();
      } else {
        error(line, "Unexpected character.");
      }
      break;
    }
  };

  bool isDigit(char c) { return c >= '0' && c <= '9'; }

  bool isAlpha(char c) {
    return (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z') || c == '_';
  }

  bool isAlphaNumeric(char c) { return isAlpha(c) || isDigit(c); }

  void identifier() {
    while (isAlphaNumeric(peek()))
      advance();

    string text = source.substr(start, current - start);
    TokenType type = keywords.count(text) ? keywords[text] : IDENTIFIER;
    addToken(type);
  }

  void number() {
    while (isDigit(peek()))
      advance();

    if (peek() == '.' && isDigit(peekNext())) {
      advance();

      while (isDigit(peek()))
        advance();
    }

    addToken(NUMBER, stod(source.substr(start, current - start)));
  }

  char peekNext() {
    if (current + 1 >= source.length())
      return '\0';
    return source[current + 1];
  }

  void String() {
    while (peek() != '"' && !isAtEnd()) {
      if (peek() == '\n')
        line++;
      advance();
    }

    if (isAtEnd()) {
      error(line, "Unterminated string.");
      return;
    }

    advance();

    string value = source.substr(start + 1, current - start - 2);
    addToken(STRING, value);
  }

  bool isAtEnd() { return current >= source.length(); }

  char advance() {
    current++;
    return source[current - 1];
  };

  bool match(char expected) {
    if (isAtEnd())
      return false;
    if (source[current] != expected)
      return false;
    current++;
    return true;
  }

  char peek() {
    if (isAtEnd())
      return '\0';
    return source[current];
  }
};