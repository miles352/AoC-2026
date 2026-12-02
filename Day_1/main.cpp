#include <algorithm>
#include <print>
#include <vector>
#include <ranges>

constexpr char data[] = {
    #embed "input.txt"
};

consteval std::vector<std::pair<int, size_t>> get_counts()
{
    auto lines = data | std::views::split('\n');
    std::vector<std::pair<int, size_t>> counts{};
    for (const auto& line : lines)
    {
        int number;
        std::from_chars(line.begin(), line.end(), number);
        auto it = std::ranges::find_if(counts, [number](const auto& a){ return a.first == number; });
        if (it != counts.end())
        {
            it->second++;
        }
        else
        {
            counts.emplace_back(number, 1);
        }
    }
    return counts;
}

// 0 second runtime lol
template <typename T>
consteval size_t pt1pt2()
{
    auto counts = get_counts();
    std::ranges::sort(counts, T{}, [](const auto& count) { return count.second; });
    return counts[0].first * counts[1].first * counts[2].first;
}

int main()
{
    constexpr size_t pt1 = pt1pt2<std::ranges::greater>();
    constexpr size_t pt2 = pt1pt2<std::ranges::less>();
    std::println("Part 1 Result: {}", pt1);
    std::println("Part 2 Result: {}", pt2);
}