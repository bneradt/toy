#include <charconv>
#include <cassert>
#include <cstdint>
#include <iostream>
#include <string>
#include <string_view>
#include <unordered_map>

class Stone
{
public:
    /** The initial number value for this stone. */
    Stone(uint64_t number);

    /** Perform an iteration of a blink.
     * @return The number of new children stones after the blink (one or two).
     */
    int blink();
    void print_leaves() const;
    void print_levels() const;

private:
    Stone* get_or_create_child(uint64_t number);
    Stone* get_or_create_child(std::string_view name);
    int blink(uint64_t this_level);
    void print_leaves(uint64_t this_level) const;

private:
    uint64_t number_;
    std::string name_;

    Stone *child1_;
    Stone *child2_;

    // Each index represents the number of children, starting at 0 is self.
    std::vector<uint64_t> num_children_per_level;
    static std::unordered_map<uint64_t, Stone*> memoized_stones;
};


std::unordered_map<uint64_t, Stone*> Stone::memoized_stones{};


Stone::Stone(uint64_t number)
  : number_{number}
  , name_{std::to_string(number_)}
  , child1_{nullptr}
  , child2_{nullptr}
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

int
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
            assert(new_number > number_); // Detect overflow.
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

int
Stone::blink()
{
    return blink(num_children_per_level.size());
}

void
Stone::print_leaves(uint64_t this_level) const
{
    if (this_level == 1) {
        std::cout << name_ << " ";
    } else {
        assert(child1_ != nullptr);
        child1_->print_leaves(this_level - 1);
        if (child2_ != nullptr) {
            child2_->print_leaves(this_level - 1);
        }
    }
}

void
Stone::print_leaves() const
{
    print_leaves(num_children_per_level.size());
}

void
Stone::print_levels() const
{
    for (auto num_children: num_children_per_level) {
        std::cout << num_children << std::endl;
    }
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

    uint64_t new_stones_this_blink{stones.size()};
    for (int i = 0; i < num_blinks; ++i) {
        std::cout << i << ": " << new_stones_this_blink << std::endl;
        new_stones_this_blink = 0;
        for (auto &stone: stones) {
            new_stones_this_blink += stone->blink();
        }
    }
    std::cout << num_blinks << ": " << new_stones_this_blink << std::endl;
    return 0;
}
