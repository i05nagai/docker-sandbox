#!/bin/bash

THIS_DIR=$(pwd)
INSTALL_PATH=${THIS_DIR}/usr

chmod 755 ./include/makedef
bash ./bootstrap
mkdir -p ${INSTALL_PATH}
./configure --prefix=${INSTALL_PATH}
make
make install
