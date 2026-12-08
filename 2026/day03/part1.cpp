#include <iostream>
#include <string>

#include <text_image.h>

unsigned int count_squares(text_image<char>& input) {
  unsigned int count = 0;

  for (size_t a = 1; a<input.X(); a++) {
    for (size_t x=0; x < input.X() - a; x++) {
      for (size_t y=0; y < input.X() - a; y++) {
        if (
            (input[x, y] == '#')
            && (input[x+a, y] == '#')
            && (input[x, y+a] == '#')
            && (input[x+a, y+a] == '#')
           )
          count ++;
      }
    }
  }

  return count;
}

int main() {
  std::string line;

  text_image<char> input;

  while (std::cin >> line) {
    for (auto& c : line) {
      input.push_back(c);
    }
    input.start_new_row();
  }


  //std::cout << input.X() << "x" << input.Y() << std::endl;
  //std::cout << input << std::endl;
  std::cout << count_squares(input) << std::endl;
  return 0;
}
