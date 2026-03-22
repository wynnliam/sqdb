// Liam Wynn, 2-25-2026, Squanto's Debugger

/*
  Here we define our own error type.
*/

#ifndef SQDB_ERROR_H
#define SQDB_ERROR_H

#include <stdexcept>
#include <cstring>

namespace sqdb {
  class error : public std::runtime_error {
    public:
      [[noreturn]]
      static void send(const std::string& what) { throw error(what); }

      [[noreturn]]
      static void send_errno(const std::string& prefix) {
        throw error(prefix + ": " + std::strerror(errno));
      }

    private:
      error(const std::string& what) : std::runtime_error(what) { }
  }
}

#endif
