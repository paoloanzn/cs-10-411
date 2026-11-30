#include <print>
#include <string>
#include <fstream>
#include <filesystem>
#include <iostream>
#include <vector>
#include <variant>
#include <exception>

// `File` contains file's content as lines.
using File = std::vector<std::string>;

// Error codes used in the `Error` object's class.
enum class ErrorCode {
  GenericFileError,
  InvalidProgram,
  OutOfRange,
  UnexpectedEndOfInput,
  UnexpectedCharacter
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

// Program -> [Nodes] + [Edges]
// [Nodes] -> Node_0, ..., Node_N
// [Edges] -> Edge_0, ..., Edge_K
// Node -> OP + [Sources] + ARGS
// [Sources] -> [Nodes]
// Edge -> (Node_0, Node_1) = ordered


struct yy_buffer_state;
yy_buffer_state* yy_scan_string(const char*);
void yy_delete_buffer(yy_buffer_state*);
extern char* yytext;
const char* uir_token_name(int token);
int yylex();

int main() {
  std::println("mlc");
  auto r = read_file("./tests/const_value.uir");
  if (File* file = std::get_if<File>(&r)) {
    print_file(*file);

    for (const auto& line : *file) {

      auto* buffer = yy_scan_string(line.c_str());
      while (int token = yylex()) {
        std::println("token: {} -> {}", uir_token_name(token),
                                               yytext);
      }
      yy_delete_buffer(buffer);
    }
  } else {
    Error err = std::get<Error>(r);
    std::println("error: {}", err.message());
    std::terminate();
  }
  return 0;
}
