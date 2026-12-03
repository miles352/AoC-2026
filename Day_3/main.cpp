#include <print>
#include <vector>
#include <ranges>

constexpr char input[]
{
    #embed "input.txt"
};

void pt1()
{
    std::vector<std::string> forest;
    for (const auto& line : input | std::views::split('\n'))
    {
        forest.emplace_back(line.begin(), line.end());
    }

    size_t squares{};

    for (size_t i{}; i < forest.size(); i++)
    {
        // assumes input is a square
        for (size_t j{}; j < forest.size(); j++)
        {
            // if this is a square, it must be the top left corner of it
            for (size_t k = 1; i + k < forest.size() && j + k < forest.size(); k++)
            {
                if (forest[i][j] == '#' // top left corner
                    && forest[i + k][j] == '#' // bottom left corner
                    && forest[i][j + k] == '#' // top right corner
                    && forest[i + k][j + k] == '#') // bottom right corner
                {
                    squares++;
                }
            }
        }
    }

    std::println("Part 1 Total Squares: {}", squares);
}

void pt2()
{
    std::vector<std::string> forest;
    for (const auto& line : input | std::views::split('\n'))
    {
        forest.emplace_back(line.begin(), line.end());
    }

    size_t squares{};

    for (size_t i{}; i < forest.size(); i++)
    {
        for (size_t j{}; j < forest.size(); j++)
        {
            for (size_t scale = 1; i + scale < forest.size() && j + scale < forest.size(); scale++)
            {
                // bound can be less than full forest size but whatever
                for (size_t rot{}; rot < forest.size(); rot++)
                {
                    // i dont wanna figure out the proper bounds, just ignore the errors. what errors? i dont see any errors
                    try
                    {
                        if (forest[i][j] == '#' // top left corner
                        && forest.at(i + scale).at(j - rot) == '#' // bottom left corner
                        && forest.at(i + rot).at(j + scale) == '#' // top right corner
                        && forest.at(i + scale + rot * 1).at(j + scale + rot * -1) == '#') // bottom right corner
                        {
                            squares++;
                        }
                    }
                    catch (std::exception& e)
                    {

                    };
                }

            }
        }
    }

    std::println("Part 2 Total Squares: {}", squares);
}

int main()
{
    pt1();
    pt2();
}