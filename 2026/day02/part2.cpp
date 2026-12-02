#include <string>
#include <unordered_map>

#include <iostream>

const std::string waypoints = "roygbv";

void step(unsigned int& steps, unsigned int& wpt_idx, unsigned int n_step = 1) {
  steps += n_step;
  wpt_idx = (wpt_idx + n_step) % waypoints.size();
}

unsigned int count_steps(std::string& program, unsigned int start_idx=0) {
  unsigned int steps = 0;

  unsigned int current_waypoint_idx = start_idx;
  unsigned int current_instruction_idx = 0;
  while (current_instruction_idx < program.size()) {
    if (waypoints[current_waypoint_idx] == program[current_instruction_idx]) {
      step(steps, current_waypoint_idx);
    }
    while (waypoints[current_waypoint_idx] != program[current_instruction_idx]) {
      step(steps, current_waypoint_idx);
    }
    current_instruction_idx ++;
  }
  return steps;
}

unsigned int count_max_steps(std::string& program) {

  /// Generate a maping from "current waypoint" x "next waypoint" -> "number of steps"
  std::unordered_map<char, std::unordered_map<char, unsigned int>> max_step;
  for (unsigned int start_idx=0; start_idx < waypoints.size(); start_idx++) {
    for (unsigned int program_idx=0; program_idx < waypoints.size(); program_idx++) {
      std::string program{waypoints[program_idx]};
      max_step [waypoints[start_idx]] [program[0]] = count_steps(program, start_idx);
      //std::cout << waypoints[start_idx] << " " << program[0] << " " << max_step [waypoints[start_idx]] [program[0]] << "\n";
    }
  }

  // Count the number of each instruction in the program
  std::unordered_map<char, int> instruction_count;
  for (auto instruction : program) {
    instruction_count[instruction] ++;
  }

  unsigned int result = 0;
  unsigned int current_waypoint_idx = 0;
  while (instruction_count.size() > 0) {
    // Find the most steps possible with the remaining instructions
    unsigned int best_step = 0;
    char best_instruction = ' ';
    for (const auto& [instruction, count] : instruction_count) {
      if (max_step [waypoints[current_waypoint_idx]] [instruction] > best_step) {
        best_step = max_step [waypoints[current_waypoint_idx]] [instruction];
        best_instruction = instruction;
      }
    }

    // Remove the best instruction from the program
    if (instruction_count[best_instruction] == 1) {
      instruction_count.erase(best_instruction);
    }
    else {
      instruction_count[best_instruction] --;
    }

    // Take the number of steps
    step(result, current_waypoint_idx, best_step);
  }

  return result;
}

int main() {

  std::string program;
  while (std::cin >> program) {
    std::cout << count_max_steps(program) << std::endl;
  }
  return 0;
}
