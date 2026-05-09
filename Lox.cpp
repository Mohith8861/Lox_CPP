#include "Scanner.hpp"
#include <cstddef>
#include <fstream>
#include <iostream>

using namespace std;

class Lox {
  bool hadError;

public:
  Lox() { hadError = false; }
  void run(const string &source) {
    Scanner scanner(source);
    vector<Token> tokens = scanner.scanTokens();
    for (Token tok : tokens) {
      cout << tok.lexeme << endl;
    }
  }

  void report(int line, string where, string message) {
    cout << "[line " << line << "] Error" << where << ": " << message << endl;
    hadError = true;
  }

  void error(int line, string message) { report(line, "", message); }

  void runPrompt() {
    string line;
    while (true) {
      cout << "> ";
      getline(cin, line);
      if (line == "exit" || line == "quit") {
        break;
      }
      run(line);
      hadError = false;
    }
  }

  void runFile(const string &path) {
    string source = "";
    ifstream file(path);
    if (file.is_open()) {
      string line;
      while (getline(file, line)) {
        source += line + "\n";
      }
      file.close();
    } else {
      cout << "Error opening file: " << path << endl;
      exit(1);
    }
    run(source);
    if (hadError) {
      exit(65);
    }
  }

  void main(int argc, char *argv[]) {
    if (argc > 2) {
      cout << "Usage: lox [file]" << endl;
    } else if (argc == 2) {
      runFile(argv[1]);
    } else {
      runPrompt();
    }
  }
};

int main(int argc, char *argv[]) {
  Lox lox;
  lox.main(argc, argv);
  return 0;
}