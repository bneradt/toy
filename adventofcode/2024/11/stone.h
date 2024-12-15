#pragma once

#include <cstdint>
#include <string>
#include <string_view>
#include <unordered_map>
#include <vector>

typedef unsigned __int128 uint128_t;

class Stone
{
public:
    /** The initial number value for this stone. */
    Stone(uint64_t number);

    /** Perform an iteration of a blink.
     *
     * @return The number of new children stones after the blink.
     */
    uint128_t blink();

private:
    /** Get the memoized node or create a new node. */
    Stone* get_or_create_child(uint64_t number);

    /** Get the memoized node or create a new node. */
    Stone* get_or_create_child(std::string_view name);

    /** Return the number of children at the given offset from this level.
     *
     * This will create the new children, or returned the memoized value if it can.
     */
    uint128_t blink(uint64_t this_level);

private:
    uint64_t number_ = 0;
    std::string name_;

    /** The first child's Stone after a blink. */
    Stone *child1_ = nullptr;

    /** The (possible) second child's Stone after a blink. */
    Stone *child2_ = nullptr;

    /** Each index represents the number of children, starting at 0 is self. */
    std::vector<uint64_t> num_children_per_level;

    /** A pointer to each Stone that has been created. */
    static std::unordered_map<uint64_t, Stone*> memoized_stones;
};
