#include <unordered_map>
#include <string>
#include <ranges>

#include <parser.h>

int main() {
  int id;
  std::unordered_map<int, int> id_counts;
  while (std::cin >> id) {
    id_counts[id]++;
  }

  std::vector<std::tuple<int, int>> sorted_counts(id_counts.size());

  for (const auto& [index, id_count]: id_counts | std::views::enumerate) {
    //const auto& [id, count] = id_count;
    sorted_counts[index] = id_count;
  }

  std::sort(sorted_counts.begin(), sorted_counts.end(), 
      [](const auto& id_count1, const auto& id_count2) {
        return std::get<1>(id_count1) > std::get<1>(id_count2);
      }
  );

  unsigned long int result = 1;
  for (int i=0; i<3; i++)
    result *= std::get<0>(sorted_counts[i]);

  std::cout << result << std::endl;

  return EXIT_SUCCESS;
}
