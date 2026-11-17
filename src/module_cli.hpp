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

/// Returns a Running Options object filled in with the arguments passed via CLI.
RunningOptions parse_cli_arguments(int argc, char** argv);

#endif  // !MODULE_CLI_HPP
