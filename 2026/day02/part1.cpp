#include <string>

#include <iostream>

const std::string waypoints = "roygbv";

void step(unsigned int& steps, unsigned int& wpt_idx) {
  steps ++;
  wpt_idx = (wpt_idx + 1) % waypoints.size();
}
unsigned int count_steps(std::string& program) {
  unsigned int steps = 0;
  //std::cout << "Program: " << program << '\n';

  unsigned int current_waypoint_idx = 0;
  unsigned int current_instruction_idx = 0;
  while (current_instruction_idx < program.size()) {
    //std::cout << program[current_instruction_idx] << "\n";
    if (waypoints[current_waypoint_idx] == program[current_instruction_idx]) {
      step(steps, current_waypoint_idx);
    }
    while (waypoints[current_waypoint_idx] != program[current_instruction_idx]) {
      step(steps, current_waypoint_idx);

      //std::cout << waypoints << "\n";
      //for (unsigned int i=0; i< current_waypoint_idx; i++)
      //  std::cout << ' ';
      //std::cout << "^\n";
      //std::cout << "Steps: " << steps << "\n";
    }
    current_instruction_idx ++;
  }

  //std::cout << "done..\n";
  return steps;
}

int main() {

  std::string program;
  while (std::cin >> program) {
    std::cout << count_steps(program) << std::endl;
  }
  return 0;
}
