#include "stone.h"

#include <charconv>
#include <cassert>
#include <cstdint>
#include <iostream>
#include <string_view>
#include <vector>

// Return pointer to the end
static char *uint128toa_helper(char *dest, uint128_t x) {
  if (x >= 10) {
    dest = uint128toa_helper(dest, x / 10);
  }
  *dest = (char) (x % 10 + '0');
  return ++dest;
}

char *uint128toa(char *dest, uint128_t x) {
  *uint128toa_helper(dest, x) = '\0';
  return dest;
}

int
main(int argc, char* argv[])
{
    if (argc <= 2) {
        std::cerr << "stone <num_blinks> [<stone_name>...]" << std::endl;
        return 1;
    }
    std::vector<Stone*> stones;
    uint64_t num_blinks{0};
    auto ret = std::from_chars(argv[1], argv[1] + strlen(argv[1]), num_blinks);
    if (ret.ec != std::errc()) {
        std::cerr << "Could not convert num blinks " << argv[1] << " to an integer." << std::endl;
        return 1;
    }

    for (int i = 2; i < argc; ++i) {
        std::string_view stone_name{argv[i]};
        uint64_t stone_number{0};
        auto ret = std::from_chars(stone_name.data(), stone_name.data() + stone_name.length(), stone_number);
        if (ret.ec != std::errc()) {
            std::cerr << "Could not convert input " << stone_name << " to an integer." << std::endl;
            return 1;
        }
        stones.push_back(new Stone{stone_number});
    }

    uint128_t new_stones_this_blink{stones.size()};
    char num_buf[1024];
    for (int i = 0; i < num_blinks; ++i) {
        std::cout << i << ": " << uint128toa(num_buf, new_stones_this_blink) << std::endl;
        new_stones_this_blink = 0;
        for (auto &stone: stones) {
            auto const previous_num_stones = new_stones_this_blink;
            new_stones_this_blink += stone->blink();
            assert(new_stones_this_blink >= previous_num_stones);
        }
    }
    std::cout << num_blinks << ": " << uint128toa(num_buf, new_stones_this_blink) << std::endl;
    return 0;
}
