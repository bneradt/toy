#include <algorithm>
#include <cassert>
#include <fstream>
#include <functional>
#include <iostream>
#include <numeric>
#include <string>
#include <unordered_map>
#include <vector>


using ids_t = std::vector<int>;

// compare(a, b) -> true
//   This function is expected to return true when a compares favoribly against b.
std::vector<int>
get_ids(ids_t const &ids, unsigned num_top, std::function<bool(int, int)> compare)
{
  std::vector<int> top_ids;
  if (num_top == 0 || ids.empty()) {
    return top_ids;
  }

  // Collect the count for every id in this map.
  std::unordered_map<int, int> id_to_count;
  for (auto const id: ids) {

    // First: update the count for whatever id this is.
    if (auto const spot = id_to_count.find(id); spot != id_to_count.end()) {
      ++spot->second;
    } else { // This is the first time we saw id.
      id_to_count.insert(std::make_pair(id, 1));
    }
  }

  assert(top_ids.empty());
  for (auto &&[id, id_count]: id_to_count) {
    if (top_ids.size() < num_top) {
      top_ids.push_back(id);
    } else {
      // Find the least top count value of this or the top_ids.
      auto weakest_index = -1;
      auto weakest_index_id = -1;
      auto weakest_index_id_count = -1;

      for (unsigned i = 0; i < top_ids.size(); ++i) {
        if (weakest_index == -1) {
          weakest_index = i;
          weakest_index_id = top_ids[i];
          weakest_index_id_count = id_to_count[weakest_index_id];
        } else {
          auto const this_top_id = top_ids[i];
          auto const this_top_id_count = id_to_count[this_top_id];

          if (compare(weakest_index_id_count, this_top_id_count)) {
            weakest_index = i;
            weakest_index_id = this_top_id;
            weakest_index_id_count = this_top_id_count;
          }
        }
      }

      if (compare(id_count, weakest_index_id_count)) {
        top_ids[weakest_index] = id;
      }
    }
  }

  // Finally, sort the ids for consistency.
  std::sort(top_ids.begin(), top_ids.end());
  return top_ids;
}

std::vector<int>
get_top_ids(ids_t const &ids, unsigned num_top)
{
  auto greaterthan = [](int a, int b) {
    return a > b;
  };
  return get_ids(ids, num_top, greaterthan);
}

std::vector<int>
get_bottom_ids(ids_t const &ids, unsigned num_top)
{
  auto lessthan = [](int a, int b) {
    return a < b;
  };
  return get_ids(ids, num_top, lessthan);
}

void
print_vector(ids_t const &ids)
{
  for (auto id: ids) {
    std::cout << id << std::endl;
  }
}

ids_t
get_ids_from_file(char const *filename)
{
  ids_t ids;
  std::ifstream fs{filename};
  for (std::string line; std::getline(fs, line);) {
    auto const id = std::stoi(line);
    ids.push_back(id);
  }
  return ids;
}

void
test()
{
  ids_t input1{};
  auto const output1 = get_top_ids(input1, 3);
  std::vector<int> expected1{};
  assert(output1 == expected1);
  auto const bottom1 = get_bottom_ids(input1, 3);
  assert(bottom1 == expected1);

  ids_t input2{2, 3, 3, 3, 2};
  auto const output2 = get_top_ids(input2, 3);
  std::vector<int> expected2{2, 3};
  assert(output2 == expected2);
  auto const bottom2 = get_bottom_ids(input2, 3);
  std::vector<int> bottom_expected2{2, 3};
  assert(bottom2 == bottom_expected2);

  ids_t input3{3, 3, 3, 2, 2, 1, 1};
  auto const output3 = get_top_ids(input3, 3);
  std::vector<int> expected3{1, 2, 3};
  assert(output3 == expected3);
  auto const bottom3 = get_bottom_ids(input3, 3);
  std::vector<int> bottom_expected3{1, 2, 3};
  assert(bottom3 == bottom_expected3);

  ids_t input4{3, 3, 3, 2, 2, 1, 1, 0};
  auto const output4 = get_top_ids(input4, 3);
  std::vector<int> expected4{1, 2, 3};
  assert(output4 == expected4);
  auto const bottom4 = get_bottom_ids(input4, 3);
  std::vector<int> bottom_expected4{0, 1, 2};
  assert(bottom4 == bottom_expected4);

  ids_t input5{3, 3, 3, 2, 2, 1, 1};
  auto const output5 = get_top_ids(input5, 2);
  std::vector<int> expected5{2, 3};
  assert(output5 == expected5);
  auto const bottom5 = get_bottom_ids(input5, 3);
  std::vector<int> bottom_expected5{1, 2, 3};
  assert(bottom5 == bottom_expected5);

  ids_t input6{8, 7, 7, 3, 3, 2, 1, 1, 0};
  auto const output6 = get_top_ids(input6, 3);
  std::vector<int> expected6{1, 3, 7};
  assert(output6 == expected6);
  auto const bottom6 = get_bottom_ids(input6, 3);
  std::vector<int> bottom_expected6{0, 2, 8};
  assert(bottom6 == bottom_expected6);

  ids_t input7{8, 7, 7, 3, 3, 2, 1, 1, 0, 6, 6, 6, 6};
  auto const output7 = get_top_ids(input7, 3);
  std::vector<int> expected7{1, 6, 7};
  assert(output7 == expected7);
  auto const bottom7 = get_bottom_ids(input7, 3);
  std::vector<int> bottom_expected7{0, 2, 8};
  assert(bottom7 == bottom_expected7);

  ids_t input8{2, 3, 3, 3, 2};
  auto const output8 = get_top_ids(input8, 0);
  std::vector<int> expected8{};
  assert(output8 == expected8);
  auto const bottom8 = get_bottom_ids(input8, 0);
  assert(bottom8 == expected8);
}

int
main(int argc, char **argv)
{
  test();
  if (argc != 2) {
    std::cerr << "Need filename with ids." << std::endl;
    return 1;
  }
  char const * filename = argv[1];
  auto ids = get_ids_from_file(filename);
  auto const most_ids = get_top_ids(ids, 3);

  print_vector(most_ids);
  auto const product = std::accumulate(most_ids.begin(), most_ids.end(), 1, [](int acc, int x) {
        return acc * x;
      });
  std::cout << "most: " << product << std::endl;

  auto const bottom_ids = get_bottom_ids(ids, 3);
  print_vector(bottom_ids);
  auto const bottom_product = std::accumulate(bottom_ids.begin(), bottom_ids.end(), 1, [](int acc, int x) {
        return acc * x;
      });
  std::cout << "fewest: " << bottom_product << std::endl;

  return 0;
}
