// Liam Wynn, 2-25-2026, Squanto's Debugger

#include <libsqdb/process.h>
#include <libsqdb/error.h>
#include <sys/ptrace.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <unistd.h>

using namespace sqdb;
using namespace std;

unique_ptr<process> process::launch(filesystem::path path) {
  pid_t result_pid;
  unique_ptr<process> proc;

  result_pid = fork();

  if (result_pid < 0) {
    error::send_errno("fork failed");
  }

  if (result_pid == 0) {
    // In the child process. Enable tracing and run the desired process.

    if (ptrace(PTRACE_TRACEME, 0, NULL, NULL) < 0) {
      error::send_errno("tracing failed");
    }

    if (execlp(path.c_str(), path.c_str(), NULL) < 0) {
      error::send_errno("exec failed");
    }
  }

  proc = make_unique<process>(result_pid, true);
  proc->wait_on_signal();

  return proc;
}

unique_ptr<process> process::attach(pid_t target_pid) {
  unique_ptr<process> proc;

  if (target_pid <= 0) {
    error::send("invalid PID");
  }

  if (ptrace(PTRACE_ATTACH, target_pid, NULL, NULL) < 0) {
    error::send("could not attach");
  }

  proc = make_unique<process>(target_pid, false);
  proc->wait_on_signal();

  return proc;
}

process::~process() {
  int status;

  //
  // First, if our owned PID is invalid, then theres nothing to do, so return.
  //

  if (owned_pid <= 0) {
    return;
  }

  //
  // Otherwise, if our process is running, stop it, and wait until we know it is
  // stopped.
  //

  if (state == process_state::running) {
    kill(owned_pid, SIGSTOP);
    waitpid(owned_pid, &status, 0);
  }

  //
  // Then we detach and then allow it to continue.
  //

  ptrace(PTRACE_DETACH, owned_pid, NULL, NULL);
  kill(owned_pid, SIGCONT);

  //
  // Lastly, if we specified we want to terminate it when we close down, then
  // issue a SIGKILL and wait for it to be killed before leaving.
  //

  if (terminate_on_end) {
    kill(owned_pid, SIGKILL);
    waitpid(owned_pid, &status, NULL, NULL);
  }
}

void process::resume() {
  // TODO: Finish me!
}

