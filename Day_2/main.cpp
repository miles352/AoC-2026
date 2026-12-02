#include <algorithm>
#include <print>
#include <ranges>
#include <unordered_map>

char data[] = {
    #embed "input.txt"
};

std::unordered_map<char, int> distances
{
    {'r', 0},
    {'o', 1},
    {'y', 2},
    {'g', 3},
    {'b', 4},
    {'v', 5},
};

size_t get_distance()
{
    size_t total{};
    char curr{'r'};
    for (char c : data)
    {
        total += (distances[c] - distances[curr] + 5) % 6 + 1;
        curr = c;
    }
    return total;
}

void pt1()
{
    std::println("Part 1 Total Distance: {}", get_distance());
}

void pt2()
{
    // sort with priority to r because it has to start at r
    std::ranges::sort(data, std::greater{}, [](char a)
    {
       return a == 'r' ? 6 : distances[a];
    });

    std::println("Part 2 Total Distance: {}", get_distance());
}

int main()
{
    pt1();
    pt2();
}
