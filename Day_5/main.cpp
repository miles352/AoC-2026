#include <algorithm>
#include <chrono>
#include <print>
#include <ranges>
#include <unordered_set>

constexpr char input[]
{
    #embed "input.txt"
};

enum class CommandType
{
    APPEND,
    MULTIPLY,
    DIVIDE,
    REPLACE,
    OCTAL,
};

struct Command
{
    size_t num1, num2;
    CommandType type;
    size_t execute(size_t number) const
    {
        switch (type)
        {
        case CommandType::APPEND:
            {
                return (number * 10) + num1;
            }
        case CommandType::MULTIPLY:
            {
                return number * num1;
            }
        case CommandType::DIVIDE:
            {
                return number / num1;
            }
        case CommandType::REPLACE:
            {
                size_t new_num{};
                size_t i{1};
                do
                {
                    size_t digit = number % 10;
                    new_num += (digit == num1 ? num2 : digit) * i;
                    i *= 10;
                    number /= 10;
                }
                while (number != 0);
                return new_num;
            }
        case CommandType::OCTAL:
            {
                size_t new_num{};
                size_t i{1};
                while (number != 0)
                {
                    new_num += (number % 8) * i;
                    i *= 10;
                    number /= 8;
                }
                return new_num;
            }
        }
    }
};

std::vector<Command> get_commands()
{
    std::vector<Command> commands;
    for (const auto& cmd : input | std::views::split('[') | std::views::drop(1))
    {
        if (cmd[0] == '*')
        {
            commands.emplace_back(cmd[1] - '0', 0, CommandType::MULTIPLY);
        }
        else if (cmd[0] == '/')
        {
            commands.emplace_back(cmd[1] - '0', 0, CommandType::DIVIDE);
        }
        else if (cmd[0] == 'o')
        {
            commands.emplace_back(0, 0, CommandType::OCTAL);
        }
        else if (cmd[0] == 'b')
        {
            commands.emplace_back(10, 0, CommandType::DIVIDE);
        }
        else if (cmd[1] == '-')
        {
            commands.emplace_back(cmd[0] - '0', cmd[3] - '0', CommandType::REPLACE);
        }
        else
        {
            commands.emplace_back(cmd[0] - '0', 0, CommandType::APPEND);
        }
    }

    return commands;
}

void pt1()
{
    std::unordered_set<size_t> unique_nums{};
    auto commands = get_commands();


    // could be recursive, but thats slower than a loop and its unlikely recursion would work if amount of combinations is increased anyways
    for (const auto& command1 : commands)
    {
        for (const auto& command2 : commands)
        {
            for (const auto& command3 : commands)
            {
                size_t number{};
                number = command1.execute(number);
                number = command2.execute(number);
                number = command3.execute(number);
                unique_nums.emplace(number);
            }
        }
    }

    std::println("Part 1 Sum: {}", std::ranges::fold_left(unique_nums, 0, std::plus()));
}

void generate(std::unordered_set<size_t>& unique_nums, const std::vector<Command>& commands, size_t number)
{
    for (const auto& command : commands)
    {
        size_t new_num = command.execute(number);
        if (new_num <= 9999 && new_num != number && !unique_nums.contains(new_num))
        {
            unique_nums.emplace(new_num);
            generate(unique_nums, commands, new_num);
        }
    }
}

void pt2()
{
    std::unordered_set<size_t> unique_nums{};
    auto commands = get_commands();

    generate(unique_nums, commands, 0);

    std::println("Part 2 Sum: {}", std::ranges::fold_left(unique_nums, 0, std::plus()));
}

int main()
{
    using namespace std::chrono;
    auto tp = system_clock::now();
    pt1();
    std::println("Part 1 took {}us to execute!", duration_cast<microseconds>(system_clock::now() - tp).count());
    tp = system_clock::now();
    pt2();
    std::println("Part 2 took {}us to execute!", duration_cast<microseconds>(system_clock::now() - tp).count());
}
