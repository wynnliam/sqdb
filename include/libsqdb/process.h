// Liam Wynn, 2-21-2026, Squanto's Debugger

/*
  Here we implement the process type. Normally I don't like using classes. But
  I think here I will buck that trend and defer to the text. I think I can learn
  additional things about how C++ classes work and it will save me headaches.

  N.B. We do not want to allow copying of the process object. Otherwise we would
  need to make copy processes. As such, all interfacing is to be done with
  pointers. This will change how we do a lot of the traditional set of classes.
  For example: no more default constructors!
*/

#ifndef SQDB_PROCESS_H
#define SQDB_PROCESS_H

#include <filesystem>
#include <memory>
#include <sys/types.h>

namespace sqdb {
  // enum class stops enumerator values from implicitly converting to or from
  // integers, and automatically qualifies the enumerator names with the name of
  // the enum.
  enum class process_state {
    stopped,
    running,
    exited,
    terminated
  };

  class process {
    public:
      static std::unique_ptr<process> launch(std::filesystem::path path);
      static std::unique_ptr<process> attach(pid_t pid);

      // YOU CANNOT USE THESE TO CONSTRUCT A PROCESS! USE launch AND attach!!!
      process() = delete;
      process(const process&) = delete;
      process& operator=(const process&) = delete;

      // If we launched the process ourselves, the onus should be on us to clean
      // it up. We do so if terminate_on_end == true.
      ~process();

      void resume();
      /*?*/ wait_on_signal();

      pid_t pid() const { return pid; }
      process_state state() const { return state; }

    private:
      process(pid_t my_pid, bool terminate_on_end)
        : owned_pid(my_pid), terminate_on_end(terminate_on_end) { }

      pid_t owned_pid = 0;
      bool terminate_on_end;
      process_state state = process_state::stopped;
  };
}

#endif
