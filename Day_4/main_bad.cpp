#include <chrono>
#include <print>
#include <ranges>

// initial solution. it takes longer than the heat death of the universe to run part 2. thought about it some more and came up
// with better solution in main.cpp

constexpr char input[]
{
    #embed "input.txt"
};

static constexpr char chars[] { "roygbv" };


size_t get_actual_cost(size_t cost, std::string_view str)
{
    bool matches{true};
    for (size_t substr_start{}; substr_start < str.size(); substr_start+=cost)
    {
        for (size_t i{}; i < std::min(cost, str.size() - substr_start); i++)
        {
            char char_to_match = str[substr_start + i];
            if (char_to_match != '?' && str[i] != char_to_match)
                matches = false;
        }
    }
    if (matches)
        return cost;
    return str.size();
}

int get_best_cost_combination(size_t curr_cost, std::string_view str)
{
    std::string substr{str};
    size_t min_cost{str.size()};
    for (size_t i{}; i < str.size(); i++)
    {
        if (str[i] == '?')
        {
            for (char c : chars)
            {
                substr[i] = c;
                int cost = get_best_cost_combination(curr_cost, substr); // get combinations
                if (cost != -1 && cost < min_cost) min_cost = cost;
            }
        }
    }
    auto a = get_actual_cost(curr_cost, substr);
    return a < min_cost ? a : min_cost; // with each combination run this
}

size_t get_cost(std::string_view str)
{
    size_t min_cost{str.size()};
    for (size_t cost{1}; cost < str.size(); cost++)
    {
        size_t best_cost = get_best_cost_combination(cost, str);
        if (best_cost < min_cost) min_cost = best_cost;
    }
    return min_cost;
}



void pt1()
{
    size_t total_cost{};
    for (const auto& line : input | std::views::split('\n'))
    {
        total_cost += get_cost(std::string_view{line.begin(), line.end()});
    }
    std::println("Total Cost: {}", total_cost);
}

void pt2()
{
    std::string big_barcode{};
    for (const auto& line : input | std::views::split('\n'))
    {
        big_barcode.append(line.begin(), line.end());
    }
    size_t total_cost = get_cost(big_barcode);
    std::println("Total Cost: {}", total_cost);
}

int main()
{
    using namespace std::chrono;
    auto tp = system_clock::now();
    pt1();
    std::println("Part 1 took {}ms to execute!", duration_cast<milliseconds>(system_clock::now() - tp).count());
    pt2();
    tp = system_clock::now();
    std::println("Part 2 took {}ms to execute!", duration_cast<milliseconds>(system_clock::now() - tp).count());
}
