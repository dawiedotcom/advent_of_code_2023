#include <iostream>
#include <string>
#include <sstream>
#include <ranges>
#include <unordered_map>
#include <map>
#include <set>
#include <queue>

#include <parser.h>

enum op_t {
  APPEND,
  MULTIPLY,
  DIVIDE,
  REPLACE,
  OCT,
  BKSP,
};

std::ostream& operator<<(std::ostream& out, const op_t& op) {
  switch (op) {
    case op_t::APPEND: return out;
    case op_t::MULTIPLY: return out << "*";
    case op_t::DIVIDE: return out << "/";
    case op_t::REPLACE: return out << "->";
    case op_t::OCT: return out << "oct";
    case op_t::BKSP: return out << "bksp";
  }
  return out;
}

struct button_t {
  op_t op;
  size_t A;
  size_t B;

  size_t apply(size_t num) const {
    switch (op) {
      case op_t::MULTIPLY: return num * A;
      case op_t::DIVIDE: return num / A;
      case op_t::APPEND: return 10 * num + A;
      case op_t::BKSP: return num / 10;
      case op_t::REPLACE:
      {
        std::string num_str = std::to_string(num);
        for (auto& c : num_str) {
          if (c == (char)(A + '0')) {
            c = B + '0';
          }
        }
        return std::stoi(num_str);
      }
      case op_t::OCT:
      {
        std::stringstream ss;
        ss << std::oct << num;
        return std::stoi(ss.str());
      }
    }
    return 0;
  }
};



std::ostream& operator<<(std::ostream& out, const button_t& button) {
  if ((button.A == 0) && (button.B == 0))
    return out << "[" << button.op << "]";
  if (button.B == 0)
    return out << "[" << button.op << button.A << "]";
  return out << "[" << button.A << button.op << button.B << "]";
}

//using input_t = std::unordered_map<size_t, button_t>;
using input_t = std::vector<button_t>;

void parse_input(std::string& input_text, input_t& input) {
  parser p(input_text);
  while (!p.done()) {
    p.to_token("[");
    switch (p.top()) {
      case '*': 
        input.emplace_back(op_t::MULTIPLY, p.next_uint(), 0);
        break;
      case '/': 
        input.emplace_back(op_t::DIVIDE, p.next_uint(), 0);
        break;
      case 'o': 
        input.emplace_back(op_t::OCT, 0, 0);
        break;
      case 'b': 
        input.emplace_back(op_t::BKSP, 0, 0);
        break;
      default:
        size_t A = p.next_uint();
        if (p.top() == '-')
          input.emplace_back(op_t::REPLACE, A, p.next_uint());
        else
          input.emplace_back(op_t::APPEND, A, 0);
    }
    p.to_token("]");
  }
}

size_t explore(input_t& input) {
  // num steps, end number and key squence
  std::priority_queue<std::tuple<int, int>> q;
  q.emplace(0, 0);
  std::map<int, std::vector<button_t>> buttons;
  buttons[0] = {};

  while (std::get<0>(q.top()) > -3) {

    auto [n_steps_, number] = q.top();
    size_t n_steps = std::abs(n_steps_);
    q.pop();

    for (auto& button : input) {
      size_t next_number = button.apply(number);
      std::cout << "(" << n_steps << ") " << number << " " << button << " " << next_number << std::endl;
      if (!buttons.contains(next_number) || (buttons[next_number].size() > n_steps + 1)) {
        buttons[next_number] = buttons[number];
        buttons[next_number].push_back(button);
        q.emplace(-(n_steps + 1), next_number);
      }
    }
  }
  std::cout << "\nQ:" << std::endl;
  while (!q.empty()) {
    auto [n_steps, number] = q.top();
    q.pop();
    std::cout << number << ": ";
    for (const auto& b : buttons[number])
      std::cout << b;
    std::cout << '\n';
  }
  std::cout << "\nRESULTS:" << std::endl;

  size_t result = 0;
  for (const auto& [number, presses] : buttons) {
    //std::cout << steps << " " << number << std::endl;
    std::cout << number << ": ";
    for (auto& b : presses) 
      std::cout << b;
    std::cout << '\n';
    result += number;
  }
  return result;
}

int main() {
  std::string input_text;
  input_t input;
  while (std::cin >> input_text) {
    parse_input(input_text, input);
  }

  //for (const auto& [i, button] : input | std::views::enumerate ) {
  //  std::cout << i << ": " << button << "\n";
  //}

  std::cout << explore(input) << std::endl;
  return 0;
}
