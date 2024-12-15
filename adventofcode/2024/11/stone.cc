#include "stone.h"

#include <charconv>
#include <cassert>
#include <cstdint>
#include <iostream>
#include <string>
#include <string_view>
#include <unordered_map>


std::unordered_map<uint64_t, Stone*> Stone::memoized_stones{};

Stone::Stone(uint64_t number)
  : number_{number}
  , name_{std::to_string(number_)}
{
    num_children_per_level.push_back(1);
}

Stone*
Stone::get_or_create_child(uint64_t number)
{
    auto spot = memoized_stones.find(number);
    if (spot != memoized_stones.end()) {
        return spot->second;
    } else {
        Stone *new_child = new Stone(number);
        memoized_stones.insert(std::make_pair(number, new_child));
        return new_child;
    }
    // Not reached.
    assert(false);
    return nullptr;
}

Stone*
Stone::get_or_create_child(std::string_view name)
{
    uint64_t child_number{0};
    auto ret = std::from_chars(name.data(), name.data() + name.length(), child_number);
    if (ret.ec != std::errc()) {
        std::cerr << "Could not convert " << name << "to an integer." << std::endl;
        assert(false);
        return nullptr;
    }
    return get_or_create_child(child_number);
}

uint128_t
Stone::blink(uint64_t this_level)
{
    bool const am_leaf = this_level == 0;
    if (am_leaf) {
        return 1;
    }
    if (this_level < num_children_per_level.size()) {
        return num_children_per_level[this_level];
    }
    if (child1_ == nullptr) {
        // First blink for this stone. Create child(ren).
        if (number_ == 0) {
            child1_ = get_or_create_child(1);
            num_children_per_level.push_back(1);
            return 1;
        } else if (name_.length() % 2 != 0) {
            auto const new_number = number_ * 2024;
            assert(new_number >= number_); // Detect overflow.
            child1_ = get_or_create_child(new_number);
            num_children_per_level.push_back(1);
            return 1;
        } else {
            auto const child_num_chars = name_.length() / 2;
            std::string_view child1_name(name_.data(), child_num_chars);
            child1_ = get_or_create_child(child1_name);

            std::string_view child2_name(name_.data() + child_num_chars, child_num_chars);
            child2_ = get_or_create_child(child2_name);
            num_children_per_level.push_back(2);
            return 2;
        }
    } else { // There are children.
        auto const next_level = this_level - 1;
        uint64_t num_new_children = child1_->blink(next_level);
        if (child2_ != nullptr) {
            num_new_children += child2_->blink(next_level);
        }
        num_children_per_level.push_back(num_new_children);
        return num_new_children;
    }

    // Not reached
    assert(false);
    return 0;

}

uint128_t
Stone::blink()
{
    return blink(num_children_per_level.size());
}

