# Create a target sqdb that represents an executable file. It only has a single
# cpp file sqdb.cpp
add_executable(sqdb sqdb.cpp)
# Add a dependency on sqdb::libsqdb. This will handle adding the public include
# directory to the paths for the build, linking against the library, and
# ensuring we're in C++17.
target_link_libraries(sqdb PRIVATE sqdb::libsqdb PkgConfig::libedit)

include(GNUInstallDirs)
install(
  TARGETS sqdb
  RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
)
