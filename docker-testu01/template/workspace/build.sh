#!/bin/bash

THIS_DIR=$(pwd)
INSTALL_PATH=${THIS_DIR}/usr

export LD_LIBRARY_PATH=${INSTALL_PATH}/lib
export LIBRARY_PATH=${INSTALL_PATH}/lib
export C_INCLUDE_PATH=/${INSTALL_PATH}/include


pushd ${INSTALL_PATH}/share/TestU01/examples
gcc birth1.c -o birth1 -ltestu01 -lprobdist -lmylib -lm
./birth1
