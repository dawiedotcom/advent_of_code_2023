#include <iostream>
#include <string>

struct checker_t {
  const std::string barcode;
  std::string instructions;
  unsigned int ip, bp;

  checker_t(const std::string& barcode, const std::string& instructions)
    : barcode(barcode)
    , instructions(instructions)
    , ip(0)
    , bp(0)
  {
    std::cout << " " << instructions << '\n';
  }
  virtual ~checker_t() {
    std::cout << " -> " << instructions << '\n';
  }

  constexpr bool check() {
    while (true) {
      if (bp == barcode.size()) {
        return true;
      }

      if (!match(barcode[bp], instructions[ip]))
        return false;

      step();
    }
  }
  constexpr void step() {
    bp ++;
    ip = (ip + 1) % instructions.size(); 
  }
  constexpr bool match(const char barcode_char, char& instruction) const {
    if (barcode_char == '?')
      return true;
    if (instruction == '?')
      instruction = barcode_char;
    return barcode_char == instruction;
  }
};

unsigned int count_instructions(const std::string& barcode) {
  unsigned int code_idx = 0; 
  std::string instructions{};

  while (code_idx < barcode.size()) {
    instructions = instructions + barcode[code_idx];
    checker_t checker(barcode, instructions);
    if (checker.check())
      return instructions.size();
    code_idx ++;
  }
  return code_idx;
}

int main() {
  std::string line;
  unsigned int result = 0;
  while (std::cin >> line) {
    std::cout << line << '\n';
    result += count_instructions(line);
  }
  std::cout << result << std::endl;
  return 0;
}
