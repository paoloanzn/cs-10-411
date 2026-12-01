#include <print>
#include <string>
#include <fstream>
#include <filesystem>
#include <iostream>
#include <vector>
#include <variant>
#include <exception>
#include <queue>
#include <optional>

// `File` contains file's content as lines.
using File = std::vector<std::string>;

// Error codes used in the `Error` object's class.
enum class ErrorCode {
  GenericFileError,
  InvalidProgram,
  OutOfRange,
  UnexpectedEndOfInput,
  UnexpectedCharacter,
  SyntaxError
};

// `Error` object's class. Use it to represent error as values with `std::variant<T, Error>`.
class Error {
  public:
    explicit Error(std::string message, ErrorCode code) : message_{message}, code_{code} {};

    const std::string& message() {
      return this->message_;
    }

    ErrorCode code() {
      return this->code_;
    }

  private:
    std::string message_;
    ErrorCode code_;
};

// Read a file at `file_path` from disk and returns a `File` object. 
// If error, it returns an `Error` object with code `GenericFileError`.
std::variant<File, Error> read_file(const std::filesystem::path& file_path) {
  std::ifstream file(file_path);
  if (!file.is_open()) return Error("Can't open file", ErrorCode::GenericFileError);
  std::vector<std::string> read_buf;
  read_buf.reserve(100);
  std::string line;
  while (std::getline(file, line)) {
    read_buf.push_back(line);
  }
  return read_buf;
}

// Print every line inside a `File` object.
void print_file(const File& file) {
  for (const auto& line : file) {
    std::println("{}", line); 
  }
}

// Imports form `./lexer.l`.
struct yy_buffer_state;
yy_buffer_state* yy_scan_string(const char*);
void yy_delete_buffer(yy_buffer_state*);
extern char* yytext;
enum UirToken: int;
const char* uir_token_name(int token);
int yylex();

// `Token` object's struct, holds a token integer type and
// the value it points to in the program as a `std::string`.
struct Token {
  UirToken type;
  std::string value;
};

// `Lexer` object's class. It wraps `./lexer.l` lexer func.
//
// Can buffer input as `std::string` objects and process them in FIFO order.
// `Lexer::next()` outputs and consumes the next token in order or return `std::nullopt` if empty.
class Lexer {
  public:
    static Lexer make() {
      Lexer l{};
      return l;
    };

    void add(const std::string& input) {
      this->input_queue_.push(input);
    }

    std::optional<Token> next() {
      // Keep loading lines until there are tokens or no input is left.
      while (this->token_queue_.empty()) {
        if (this->input_queue_.empty()) return std::nullopt;

        auto* read_buf = yy_scan_string(this->input_queue_.front().c_str());
        while (int token = yylex()) {
          this->token_queue_.push({static_cast<UirToken>(token), std::string(yytext)});
        }
        yy_delete_buffer(read_buf);
        this->input_queue_.pop();
      }

      Token t = std::move(this->token_queue_.front());
      this->token_queue_.pop();
      return t;
    }

  private:
    explicit Lexer() {};

    std::queue<std::string> input_queue_;
    std::queue<Token> token_queue_;
};

// `Parser` object's class. It provides utilities to parse `Token` objects
// againts this specific grammar:
//
// file     := binding+ EOF
// binding  := DEF rhs
// rhs      := OP atom* ATTR* | atom
// atom     := REF | INT | BOOL | '[' atom* ']'
//
class Parser {
  public:
    explicit Parser(std::vector<Token> tokens) : tokens_{tokens} {};

    const Token* peek() {
      if (this->cursor_ >= this->tokens_.size()) return nullptr; 
      return &this->tokens_[this->cursor_];
    }

    const Token* consume() {
      auto* t = this->peek();
      if (t) this->cursor_ += 1;
      return t;
    }

  private:
    std::vector<Token> tokens_;
    std::size_t cursor_ = 0;
};

constexpr std::size_t max_allowed_file_size_bytes = 4096;

int main() {
  std::println("mlc");
  auto r = read_file("./tests/const_value.uir");
  std::vector<Token> tokens;

  if (File* file = std::get_if<File>(&r)) {
    print_file(*file);
    Lexer l = Lexer::make();
    for (const auto& line : *file) {
      l.add(line);
    }

    while (auto token = l.next()) tokens.push_back(*token);
  } else {
    Error err = std::get<Error>(r);
    std::println("error: {}", err.message());
    std::terminate();
  }

  for (const auto& token : tokens) {
    std::println("token: {} -> {}", uir_token_name(token.type), token.value);
  }
  return 0;
}
