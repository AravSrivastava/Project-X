#pragma once

#include <string_view>

enum class Command{
    run,
    build,
    help,
    unknown
};

Command parseCommand(std::string_view command);
