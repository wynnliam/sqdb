# Squanto's Debugger (SQDB)
Welcome to Squanto's Debugger. The intent of this project is to learn how
debuggers, x86-64, and Linux work. The hope is that this will make me a better
programmer.

I am following Sy Brand's *Building a Debugger* book. Because it requires
`vcpkg` I am using the Windows Subsystem for Linux

# To Build
* The text walks through the steps of setting up cmake and vcpkg. However, I ran
  into some additional errors following these. So here is my process for getting
  this set up

* First, install the following packages:
1. `sudo apt-get install pkg-config`
2. `sudo apt-get install autoconf libtool`
3. `sudo apt-get install libncurses-dev`

* Next, set up vcpkg:
1. `git clone https://github.com/microsoft/vcpkg.git`

* Now to actually build:
1. `./bootstrap-vcpkg.sh`
  * N.B. You only need to run this one time, then you can do several builds.
2. `cd /path/to/sqdb`
3. `mkdir build`
4. `cd build`
5. `cmake .. -DCMAKE_TOOLCHAIN_FILE=/path/to/vcpkg/scripts/buildsystems/vcpkg.cmake`
