// Liam Wynn, 12-30-2025, Squanto's Debugger

#include <libsqdb/libsqdb.h>

#include <algorithm>
#include <editline/readline.h>
#include <iostream>
#include <sstream>
#include <string>
#include <string_view>
#include <sys/ptrace.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <unistd.h>
#include <vector>

namespace {
  pid_t attach(int argc, const char** argv) {
    int exec_result;
    pid_t pid;
    const char* program_path;
    long ptrace_result;

    pid = 0;

    //
    // N.B. it's best to use std::string_view to read arguments. Otherwise we
    // are left with two options: gross C routines and dynamically allocating an
    // std::string just for a comparison.
    //

    if (argc == 3 && argv[1] == std::string_view("-p")) {
      // Passing PID directly.

      pid = std::atoi(argv[2]);

      if (pid <= 0) {
        std::cerr << "invalid pid" << std::endl;
        return -1;
      }

      // PTRACE_ATTACH is how we first attach to a process. On success, we can
      // start and stop the process as we please.
      ptrace_result = ptrace(PTRACE_ATTACH, pid, NULL, NULL);

      if (ptrace_result < 0) {
        // N.B. perror will get the error description for errno and print it.
        std::perror("could not attach");
        return -1;
      }
    } else {
      // Passing program name.

      program_path = argv[1];
      pid = fork();

      if (pid < 0) {
        std::perror("could not attach");
        return -1;
      }

      if (pid == 0) {
        // In child process; execute the debugee.

        // First set up the child process to be traceable.
        ptrace_result = ptrace(PTRACE_TRACEME, 0, NULL, NULL);
        if (ptrace_result < 0) {
          std::perror("tracing failed");
          return -1;
        }

        // Now execute the given argument. TODO: What do we do about args for
        // debugee?
        exec_result = execlp(program_path, program_path, NULL);
        if (exec_result < 0) {
          std::perror("exec failed");
          return -1;
        }
      }
    }

    return pid;
  }

  std::vector<std::string> split(std::string_view str, char delimiter) {
    std::string item;
    std::vector<std::string> out;
    std::stringstream ss{ std::string(str) };

    out = {};

    while (std::getline(ss, item, delimiter)) {
      out.push_back(item);
    }

    return out;
  }

  // TODO: Can these be made constant?
  bool is_prefix(std::string_view str, std::string_view of) {
    if (str.size() > of.size()) {
      return false;
    }

    return std::equal(str.begin(), str.end(), of.begin());
  }

  void resume(pid_t pid) {
    long ptrace_result;

    ptrace_result = ptrace(PTRACE_CONT, pid, NULL, NULL);
    if (ptrace_result < 0) {
      std::perror("could not continue");
      std::exit(-1);
    }
  }

  void wait_on_signal(pid_t pid) {
    int wait_options;
    pid_t wait_result;
    int wait_status;

    wait_options = 0;
    wait_result = waitpid(pid, &wait_status, wait_options);

    if (wait_result < 0) {
      std::perror("waitpid failed");
      std::exit(-1);
    }
  }

  void handle_command(pid_t pid, std::string_view line) {
    std::vector<std::string> args;
    std::string command;

    args = split(line, ' ');
    command = args[0];

    if (is_prefix(command, "continue")) {
      resume(pid);
      wait_on_signal(pid);
    } else {
      std::cerr << "unknown command: " << command << std::endl;
    }
  }
}

int main(int argc, const char** argv) {
  char* line;
  std::string line_str;
  pid_t pid;
  int wait_options;
  pid_t wait_result;
  int wait_status;

  //
  // Make sure the user enters proper arguments. This will appear as one of the
  // following:
  //
  // $ sqdb -p 1234
  //
  // Wherein they've entered (at least) 3 args. So arg 2 is a PID. OR:
  //
  // $ sqdb notepad.exe
  //
  // Wherein they've entered two args. The second is an executable to boot.
  //

  if (argc == 1) {
    std::cerr << "no arguments given" << std::endl;
    return -1;
  }

  sqdb::say_hello();

  //
  // Capture the debugee PID and attach to it.
  //
  // When a process is marked as traced, the OS will pause it. However, as the
  // debugger, we don't actually know it is paused. We cannot assume it is
  // instant. The OS provides waitpid to pause this program until we know the
  // traced program is totally paused.
  //

  std::cout << "loading target process..." << std::endl;

  pid = attach(argc, argv);

  wait_options = 0;
  wait_result = waitpid(pid, &wait_status, wait_options);
  if (wait_result < 0) {
    std::perror("waitpid failed");
    return -1;
  }

  std::cout << "got the target process" << std::endl;

  //
  // Now start the command line interface
  //

  line = NULL;
  while ((line = readline("sqdb> ")) != NULL) {
    // If the user enters an empty line, then repeat the last command.
    if (line == std::string_view("")) {
      free(line);

      if (history_length > 0) {
        line_str = history_list()[history_length - 1]->line;
      }
    } else {
      line_str = line;
      // Add the entered line to our input history. N.B. this is provided by
      // libedit.
      add_history(line);
      // readline does allocate memory, so we need to free it.
      free(line);
    }

    if (!line_str.empty()) {
      handle_command(pid, line_str);
    }
  }

  return 0;
}
