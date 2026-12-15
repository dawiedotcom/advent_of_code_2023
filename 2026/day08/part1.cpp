#include <iostream>
#include <string>

#include <parser.h>

void parse_input(std::string& seed, size_t& start, size_t& length) {
  std::string line;

  std::cin >> seed;
  std::cin >> seed;

  getline(std::cin, line);

  getline(std::cin, line);
  parser p(line);
  start = p.next_int();
  std::cout << line << " - " << start << '\n';

  getline(std::cin, line);
  p.set_line(line);
  length = p.next_int();
  std::cout << line << " - " << length << '\n';
}

std::string generate_password(std::string& seed, size_t start, size_t length) {
  int n = 0;
  std::cout << start << " " << length << std::endl;
  while (seed.size() < start + length) {
    std::string sub = seed.substr(n, n+1);
    seed.append(sub.rbegin(), sub.rend());
    std::cout << seed << '\n';
    n++;
  }
  return seed.substr(start-1, length);
}

int main() {
  std::string seed;
  size_t start, length;


  parse_input(seed, start, length);

  std::cout << generate_password(seed, start, length) << '\n';
  return 0;
}
