#include <fstream>
#include <iostream>
#include <stdint.h>
#include <string>
#include <unordered_set>

typedef struct Point {
  uint16_t x;
  uint16_t y;

  bool operator==(const Point &other) const {
    return x == other.x && y == other.y;
  }

  Point oy(const uint16_t o) const { return {x, static_cast<uint16_t>(y + o)}; }
  Point ox(const uint16_t o) const { return {static_cast<uint16_t>(x + o), y}; }
  Point oxoy(const uint16_t o) const {
    return {static_cast<uint16_t>(x + o), static_cast<uint16_t>(y + o)};
  }
  Point oxoy(const uint16_t ox, const uint16_t oy) const {
    return {static_cast<uint16_t>(x + ox), static_cast<uint16_t>(y + oy)};
  }
} Point;

typedef struct Hash {
  size_t operator()(const Point &p) const {
    return (static_cast<uint16_t>(p.x) << 16) | p.y;
  }
} Hash;

size_t get(const std::string &filename, std::unordered_set<Point, Hash> &map) {
  std::ifstream file(filename);

  std::string line;
  size_t flowers = 0;
  uint16_t y = 0;
  while (std::getline(file, line)) {
    if (y == 0) {
      flowers = line.length();
    }
    for (size_t x = 0; x < line.length(); x++) {
      if (line[x] == '#') {
        map.insert({static_cast<uint16_t>(x), y});
      }
    }
    y++;
  }

  return flowers;
}

uint64_t silver(const std::unordered_set<Point, Hash> &in,
                const size_t flower_man) {
  uint64_t solve = 0;

  for (const Point &p : in) {
    for (size_t i = 1; i < flower_man; i++) {
      Point far_x = p.ox(i);
      Point far_y = p.oy(i);
      Point far_xy = p.oxoy(i);

      if (in.contains(far_x) && in.contains(far_y) && in.contains(far_xy)) {
        solve++;
      }
    }
  }

  return solve;
}

// this guy is satan
// we only really need to calculate the "skewed" trees here,
// the grid-like ones got mathed by silver
uint64_t gold(const std::unordered_set<Point, Hash> &in,
              const size_t flower_man) {
  uint64_t solve = 0;

  // so, what the hell is going on in this puzzle?
  // let p = (1, 0) (x,y)
  // traverse next row to find another tree...
  // p2 = (4, 1) is found
  // then we look below for both, by the same vector...
  // xdiff = p2x - px = 3
  // ydiff = p2y - py = 1
  // so vector [-ydiff, xdiff]
  // projected_p = (px - ydiff, py + xdiff) = (0, 3)
  // projected_p2 = (p2x - ydiff, p2y + xdiff) = (3, 4)
  // if all of these exist, we just found a square :3
  // this doesnt work when p2x < px, so we just...
  // ignore cases where p2x < px. lol.
  // it will find us the correct amount when we do this regardless.
  for (const Point &p : in) {
    for (uint16_t y = p.y + 1; y < flower_man; y++) {
      for (uint16_t x = p.x + 1; x < flower_man; x++) {
        // see func def to see why i subtract here
        Point p2 = p.oxoy(x - p.x, y - p.y);

        if (!in.contains(p2)) {
          continue;
        }

        uint16_t xdiff = p2.x - p.x;
        uint16_t ydiff = p2.y - p.y;
        Point projected_p = p.oxoy(-ydiff, xdiff);
        Point projected_p2 = p2.oxoy(-ydiff, xdiff);

        if (in.contains(projected_p) && in.contains(projected_p2)) {
          solve++;
        }
      }
    }
  }

  return solve;
}

int main(int argc, char **argv) {
  std::string filename;

  if (argc == 1) {
    filename = "test.txt";
  } else {
    filename = argv[1];
  }

  std::unordered_set<Point, Hash> trees = {};
  size_t flower_man = get(filename, trees);

  uint64_t slvr = silver(trees, flower_man);
  std::cout << "Silver: " << slvr << std::endl;
  std::cout << "Gold:   " << slvr + gold(trees, flower_man) << std::endl;
  return 0;
}
