#include <chrono>
#include <print>
#include <ranges>

constexpr char input[]
{
    #embed "input.txt"
};


size_t get_count(std::string_view str)
{
    // goal is to find shortest substring from the beginning of str that can be repeated to get the full string

    // the main loop will increase the length of the substring, starting at 1. if a match is found, it must be the shortest
    // because we start with smallest count and increase

    // within each loop the substring is compared against the full string at each count divided section
    // if a question mark is encountered in the full string, that character matches no matter what it is

    // if a question mark is encountered in the substring and there is not a question mark in the full string section
    // its being compared against, then that substring char should be replaced with the known character. if this substring ends
    // up being correct then that question mark must always be that character;
    // meaning a question mark in the winning substring cannot change multiple times to match later sections in the full string, it gets locked in place

    // examples where [x] is the index of the main count loop and total progress creating a string out of substrings is shown
    // ??bg?v??
    //
    // [0]
    // ?|?|b(pattern set to b)b(fail)
    //
    // [1]
    // ??|bg|(pattern set to bg)bg(fail)
    //
    // [2]
    // ??b|g?v|(pattern set to g?v)(fail)
    //
    // [3]
    // ??bg|?vbg(pattern set to ?vbg)(success)
    //
    //
    // rgbrgbrgbr
    //
    // [0]
    // r|r(fail)
    //
    // [1]
    // rg|rg(fail)
    //
    // [2]
    // rgb|rgb|rgb|r(success)

    for (size_t count{1}; count < str.size(); count++)
    {
        std::string substr{str.begin(), str.end()};
        bool matches {true};
        for (size_t section_start{}; section_start < str.size(); section_start += count)
        {
            for (size_t i{}; i < std::min(count, str.size() - section_start); i++)
            {
                char comparing_against = str[section_start + i];

                // If the substring is to continue matching future substrings, then we lock in the question mark to
                // represent the current character so this match doesnt fail
                if (substr[i] == '?' && comparing_against != '?')
                {
                    substr[i] = comparing_against;
                }

                if (comparing_against != '?' && substr[i] != comparing_against)
                {
                    matches = false;
                    break;
                }
            }
            if (!matches) break;
        }
        if (matches) return count;
    }
    return str.size();
}

void pt1()
{
    size_t total_cost{};
    for (const auto& line : input | std::views::split('\n'))
    {
        total_cost += get_count(std::string_view{line.begin(), line.end()});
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
    size_t total_cost = get_count(big_barcode);
    std::println("Total Cost: {}", total_cost);
}

int main()
{
    using namespace std::chrono;
    auto tp = system_clock::now();
    pt1();
    std::println("Part 1 took {}ms to execute!", duration_cast<milliseconds>(system_clock::now() - tp).count());
    tp = system_clock::now();
    pt2();
    std::println("Part 2 took {}ms to execute!", duration_cast<milliseconds>(system_clock::now() - tp).count());
}
