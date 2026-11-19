#ifndef MODULE_CLI_HPP
#define MODULE_CLI_HPP

#include <string>

struct RunningOptions {
    std::string match;
    std::string input_file;
    short checks_left;

    RunningOptions() {
	checks_left = 3;
    }
};

RunningOptions parse_cli_arguments(int argc, char** argv);

#endif