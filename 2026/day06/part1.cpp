#include <iostream>
#include <string>
#include <unordered_map>
#include <vector>
#include <set>

#include <parser.h>

using node_t = std::set<size_t>;

struct graph_t {
  std::unordered_map<size_t, node_t> connections;

  graph_t() = default;

  void add_connection(size_t id1, size_t id2) {
    connections[id1].insert(id2);
    connections[id2].insert(id1);
  }

  void remove_node(size_t id) {
    for (auto& id2 : connections[id]) {
      connections[id2].erase(id);
    }
    connections.erase(id);
  }

  void remove_boundary() {
    std::set<size_t> to_remove;
    for (const auto& [id, c] : connections) {
      if (c.size() <= 3) {
        to_remove.insert(id);
      }
    }
    for (auto& id : to_remove) {
      remove_node(id);
    }
  }
};

int main() {
  std::string line;
  graph_t graph;
  while (std::cin >> line) {
    parser p(line);
    size_t id1 = p.next_int();
    while (!p.done()) {
      size_t id2 = p.next_uint();
      graph.add_connection(id1, id2);
    }
  }

  while (graph.connections.size() > 1) {
    graph.remove_boundary();
  }

  std::cout << graph.connections.begin()->first << std::endl;

  return 0;
}
