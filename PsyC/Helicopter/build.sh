#!/bin/bash

set -e

kernel_dir() {
  # USER: Please decomment this line and replace
  #  <Path/To/Asterios/Engine> with the full path to the location
  #  of your installation of ASTERIOS Engine
  #echo -K <Path/To/Asterios/Engine>
  :
}

#################
# STEP 0: CLEANUP
#################

echo -e "[0] Cleaning up build directory...\n"
rm -rf build_dir/

########################
# Build the PsyC Program
########################

echo -e "[1] Generating Ninja build system ...\n"
kbuildgen -b build_dir generate $(kernel_dir) --cleanup -f ./project.json5

echo -e "\n[2] Building ..."
kbuildgen -b build_dir build
