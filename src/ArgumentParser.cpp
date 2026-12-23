#include "../include/ArgumentParser.hpp"
#include "../include/Command.hpp"
#include "../include/FileStatus.hpp"

#include <iostream>
#include <string_view>
#include <filesystem>

bool parseArguments(int argc, const char** argv, Config& config) {
    if (argc < 2) return false;

    config.command_ = parseCommand(argv[1]);

    switch (config.command_) {
        case Command::run:
        case Command::build: {
            if (argc < 3) return false;

            std::filesystem::path filepath = argv[2];
            FileStatus file_status = validateFile(filepath);

            switch (file_status) {
                case FileStatus::NotFound:
                    std::cerr << "File not found.\n";
                    return false;

                case FileStatus::NotRegularFile:
                    std::cerr << "Not a regular file.\n";
                    return false;

                case FileStatus::InvalidExtension:
                    std::cerr << "Invalid extension.\n";
                    return false;

                case FileStatus::Valid:
                    break;
            }

            config.filepath_ = filepath;

            for (int i = 3; i < argc; ++i) {
                std::string_view arg = argv[i];

                if (arg == "--stats") {
                    config.showStats_ = true;
                }
                else if (arg.starts_with("--std=")) {
                    std::string_view version = arg.substr(6);

                    if (version == "17" or version == "20" or version == "23")
                        config.cppStandard_ = version;
                    else
                        return false;
                }
                else if (arg.starts_with("-O")) {
                    std::string_view optimization = arg.substr(2);

                    if (optimization == "0" or
                        optimization == "1" or
                        optimization == "2" or
                        optimization == "3")
                        config.optimization_ = optimization;
                    else
                        return false;
                }
                else {
                    return false;
                }
            }

            return true;
        }

        case Command::help:
            return true;

        case Command::unknown:
            return false;
    }

    return false;
}