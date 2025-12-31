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
  PRIVATE include
  PUBLIC ${CMAKE_SOURCE_DIR}/include
)
