#include "module_cli.hpp"

/// Returns a Running Options object filled in with the arguments passed via CLI.
RunningOptions parse_cli_arguments(int argc, char** argv) {
  RunningOptions run_opt;
  for (int i = 1; i < argc; ++i) {
      std::string param = argv[i];
    
      if (param[0] == '-') {
	  if (param[1] == 'h') 
	      // Call usage, 
	  if (i == argc-1)
	      // call usage, Invalid use
	  if (param[1] == 'c') {
	      param = argv[++i];
	      if (param.substr(param.size()-4, 4) != ".skm")
		  // Call usage
	      run_opt.checks_left = std::stoi(param);
	  } else if (param[1] == 'm') {
	      param = argv[++i];
	      if (param.substr(param.size()-4, 4) != ".skp")
		  // Call usage
	      run_opt.match = param;
	  }
      } else {
	  run_opt.input_file = param;
      }
  }

  return run_opt;
}
