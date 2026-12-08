#include <iostream>
#include <string>

#include <text_image.h>

unsigned int count_squares(text_image<char>& input) {
  unsigned int count = 0;

  for (size_t a = 1; a<input.X(); a++) {
    for (size_t r=0; r < (a+1)/2.0; r++) {
      for (size_t x=0; x < input.X() - a; x++) {
        for (size_t y=0; y < input.X() - a; y++) {
          if ((
                (input[x+r, y] == '#')
                && (input[x+a, y+r] == '#')
                && (input[x, y+a-r] == '#')
                && (input[x+a-r, y+a] == '#')
              ) || (
                (input[x, y+r] == '#')
                && (input[x+a-r, y] == '#')
                && (input[x+r, y+a] == '#')
                && (input[x+a, y+a-r] == '#')
              )
             )
            count ++;
        }
      }
    }
  }
  /*
  std::cout << input.X() << "x" << input.Y() << '\n';
  for (size_t x=0; x < input.X()-1; x++) {
    for (size_t y=0; y < input.Y()-1; y++) {
      if (input[x, y] != '#')
        continue;

      for (size_t a = 1; a<std::min(input.X()-x, input.Y()-y); a++) {
        for (size_t r=0; r < (a+1)/2.0; r++) {
          //std::cout << x << " " << y << " " << a << " " << r << '\n';
          if ((
                (input[x+r, y] == '#')
                && (input[x+a, y+r] == '#')
                && (input[x, y+a-r] == '#')
                && (input[x+a-r, y+a] == '#')
              ) || (
                (input[x, y+r] == '#')
                && (input[x+a-r, y] == '#')
                && (input[x+r, y+a] == '#')
                && (input[x+a, y+a-r] == '#')
              )
             )
            count ++;
        }
      }
    }
  }
  */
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

  std::cout << count_squares(input) << std::endl;
  return 0;
}
