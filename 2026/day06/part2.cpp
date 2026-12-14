#include <iostream>
#include <string>
#include <unordered_map>
#include <vector>
#include <set>
#include <map>
#include <queue>

#include <parser.h>
#include <text_image.h>
#include <show.h>

using node_t = std::set<size_t>;

struct graph_t {
  std::unordered_map<size_t, node_t> connections;
  std::map<size_t, std::tuple<int, int>> positions;

  graph_t() = default;
  graph_t(const graph_t&) = default;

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

  size_t find_centre_node() const {
    graph_t copy{*this};
    while (copy.connections.size() > 1) {
      copy.remove_boundary();
    }
    return copy.connections.begin()->first;
  }

  void shortest_paths(size_t start_node, std::unordered_map<size_t, int>& dist) {
    std::set<size_t> seen{};
    std::unordered_map<size_t, size_t> prev;
    std::priority_queue< std::tuple< int, size_t > > q;
    for (auto& [id, _] : connections) {
      dist[id] = connections.size();
      prev[id] = 0;
    }
    q.emplace(0, start_node);
    dist[start_node] = 0;

    while (!q.empty()) {
      auto [priority, id] = q.top();
      size_t d = std::abs(priority);
      q.pop();

      if (seen.contains(id))
        continue;

      seen.insert(id);
      const auto& neighbors = connections[id];
      for (const auto& next_id : neighbors) {
        int next_dist = d+1;
        if (!seen.contains(next_id)) {
          q.emplace(-next_dist, next_id);
        }
        if (next_dist < dist[next_id]) {
          dist[next_id] = next_dist;
          prev[next_id] = id;
        }
      }
    }
  }

  void fill_positions() {

    std::unordered_map<size_t, int> d1, d2, d3;
    std::set<std::tuple<int, int>> taken_positions;
    size_t south_id = 1;
    int south = std::get<1>(positions[south_id]);

    size_t north_id = 1;
    int north = std::get<1>(positions[north_id]);

    shortest_paths(1, d1);
    shortest_paths(2, d2);
    shortest_paths(3, d3);

    std::queue<std::tuple<int, int>> q;

    auto [x1, y1] = positions[1];
    auto [x2, y2] = positions[2];
    auto [x3, y3] = positions[3];



    const std::vector<std::tuple<int, int>> steps{{-1, 0}, {1, 0}, {0, -1}, {0, 1}};
    //while (positions.size() < connections.size()) {
      while (!q.empty())
        q.pop();


      for (const auto& [id, _] : positions) {
        for (auto n : connections[id]) {
          if (!positions.contains(n))
            q.emplace( n, id );
        }
      }

      while (!q.empty()) {
        auto [id, neighbor_id] = q.front();
        q.pop();
        if (positions.contains(id)) {
          continue;
        }
        auto [neighbor_x, neighbor_y] = positions[neighbor_id];

        int new_x=0, new_y=0, pot_count=0;
        for (auto [dx, dy] : steps) {

          int pot_x = neighbor_x + dx;
          int pot_y = neighbor_y + dy;
          if (taken_positions.contains({pot_x, pot_y}))
            continue;
          if (connections[id].size() < 3 && (pot_y < south || pot_y > north))
            continue;
          auto pot_d1 = std::abs(x1 - pot_x) + std::abs(y1 - pot_y);
          auto pot_d2 = std::abs(x2 - pot_x) + std::abs(y2 - pot_y);
          auto pot_d3 = std::abs(x3 - pot_x) + std::abs(y3 - pot_y);


          if ( (pot_d1 == d1[id]) && (pot_d2 == d2[id]) && (pot_d3 == d3[id])) 
          {
            new_x = pot_x;
            new_y = pot_y;
            pot_count ++;

            //std::cout << " " << id << " @ " << new_x << "," << new_y 
            //  << " (from " << neighbor_id << ")"
            //  << " [1: " << pot_d1 << " = " << d1[id] << ", "
            //  << " 2: " << pot_d2 << " = " << d2[id] << ", "
            //  << " 3: " << pot_d3 << " = " << d3[id] << "]"
            //  << "\n";
          }

        }

        if (pot_count == 1) {
          //std::cout << " " << id << " @ " << new_x << "," << new_y << '\n';
          positions[id] = {new_x, new_y};

          taken_positions.emplace(new_x, new_y);

          for (auto c : connections[id]) {
            if (!positions.contains(c)) {
              q.emplace(c, id);
            }
          }

          if (new_y < south) {
            south = new_y;
            x1 = new_x;
            y1 = new_y;
            south_id = id;
            shortest_paths(id, d1);
          }
          if (new_y > north) {
            north = new_y;
            x2 = new_x;
            y2 = new_y;
            north_id = id;
            shortest_paths(id, d2);
          }
        }
        //std::cout << std::endl;

      }
    //  break;
    //}

    std::cout << "#on q: " << q.size() << "\n#missing positions: " << (connections.size() - positions.size()) << std::endl;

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

  std::cout << graph.connections.size() << std::endl;

  if (graph.connections.size() == 9) {
    graph.positions[1] = {11, 20};
    graph.positions[2] = {10, 22};
    graph.positions[3] = {12, 20};
  }
  else {
    graph.positions[1] = {47, 30};
    graph.positions[2] = {29, 59};
    graph.positions[3] = {56, 35};
  }

  graph.fill_positions();



  std::cout << "#nodes = " << graph.connections.size() << std::endl;
  std::cout << "#positions = " << graph.positions.size() << std::endl;
  int min_x=10000,
      max_x=0,
      min_y=10000,
      max_y=0;
  for (auto& [id, pos] : graph.positions) {
    auto [x, y] = pos;
    //std::cout << id << " @ " << x << "," << y << '\n';
    min_x = (x < min_x) ? x : min_x;
    max_x = (x > max_x) ? x : max_x;
    min_y = (y < min_y) ? y : min_y;
    max_y = (y > max_y) ? y : max_y;
  }
  std::cout << "x in [" << min_x << ',' << max_x << "]\n";
  std::cout << "y in [" << min_y << ',' << max_y << "]\n";

  text_image<char> grid;
  for (int y=min_y; y<=max_y; y++) {
    for (int x=min_x; x<=max_x; x++) {
      grid.push_back(' ');
    }
    grid.start_new_row(); 
  }
  for (const auto& [id, _] : graph.connections) {
    auto [x, y] = graph.positions[id];
    if (x < min_x || y<min_y || x>max_x || y>max_y)
      continue;
    grid[ x-min_x, max_y-y ] = (id < 10) ? (char)('0' + id) : (id == 2026) ? 'X' : '.';

  }
  for (int id=1; id<=3; id++) {
    auto [x, y] = graph.positions[id];
    grid[ x-min_x, max_y-y ] = (char) (id + '0');
  }

  std::cout << grid << '\n';

  auto [x, y] = (graph.connections.size() == 9) 
    ? graph.positions[7]
    : graph.positions[2026];
  std::cout << x << "," << y << std::endl;

  return 0;
}
