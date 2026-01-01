# Creates a single target called "libsqdb" with a single source file libsqdb.cpp
add_library(libsqdb libsqdb.cpp)
# What I think is going on here is we make what is basically an alias for
# libsqdb that we call "sqdb::libsqdb". This is a good practice since it
# prevents collisions in names.
add_library(sqdb::libsqdb ALIAS libsqdb)

# By default, libraries in CMake come out as "lib[target name]". Our target name
# is "libsqdb". So the default behavior is to come out as "liblibsqdb". We
# change the target name to be "sqdb" and so the result will be "libsqdb"
set_target_properties(
  libsqdb
  PROPERTIES OUTPUT_NAME sqdb
)

# Basically says "anything compiled against libsqdb will use cxx_std_17 since it
# is public.
target_compile_features(libsqdb PUBLIC cxx_std_17)

# Specify the include directories. We want src/include to be private because
# dependent targets shouldn't transitively add it to their include directories.
# However, we do want dependent targets to include sqdb/include, and so we make
# that public.
target_include_directories(
  libsqdb
  # Here we employ generator expressions to help us determine where to look for
  # public headers. This matters if the user is using an installed version vs
  # the direct source tree.
  PUBLIC
    # If the user is accessing an installed version of libsqdb, the public
    # headers live in the include directory relative to the install location.
    $<INSTALL_INTERFACE:include>
    # If the user is using a version in the build tree, then we should use
    # include as found in the source tree For example: building the sqdb
    # executable directly
    $<BUILD_INTERFACE:${CMAKE_SOURCE_DIR}/include>
  PRIVATE
    ${CMAKE_SOURCE_DIR}/src/include
)

# GNUInstallDirs module contains variables that specify common installation
# directories. For example: /include for headers and /lib for libraries.
include(GNUInstallDirs)

# Using GNUInstallDirs, we create an export target sqdb-targets with info about
# where to install the different components of the project.
install(
  TARGETS libsqdb
  EXPORT sqdb-targets
  LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
  ARCHIVE DESTINATION ${CMAKE_INSTALL_LIBDIR}
  RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
  INCLUDES DESTINATION ${CMAKE_INSTALL_INCLUDEDIR}
)

# Install the public headers.
install(
  DIRECTORY ${PROJECT_SOURCE_DIR}/include/
  DESTINATION ${CMAKE_INSTALL_INCLUDEDIR}
)

# This makes sqdb importable by other CMake projects.
install(
  EXPORT sqdb-targets
  FILE sqdb-config.cmake
  NAMESPACE sqdb::
  DESTINATION ${CMAKE_INSTALL_DIR}/cmake/sqdb
)
