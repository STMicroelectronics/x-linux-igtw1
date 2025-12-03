#!/bin/bash
# Copyright (c) 2025 STMicroelectronics. All rights reserved.
#
# This software component is licensed by ST under BSD 3-Clause license,
# the "License"; You may not use this file except in compliance with the
# License. You may obtain a copy of the License at:
#                     opensource.org/licenses/BSD-3-Clause

#check if we are in correct directory:
#1. layers folder exists, laters/meta-st exists

LAYERS_DIR=""


if [ -d "layers" ] && [ -d "layers/meta-st" ]; then
    LAYERS_DIR="./"
    echo "layers dir found, starting integration"
elif [ -d "../layers" ] && [ -d "../layers/meta-st" ]; then
    LAYERS_DIR="../"
    echo "layers dir found, starting integration"
elif [ -d "./MP2_build/layers" ] && [ -d "./MP2_build/layers/meta-st" ]; then
    LAYERS_DIR="MP2_build/"
    echo "layers dir found, starting integration"
else
    echo "layers Directory not found, Initializing repo in current Dir"
    LAYERS_DIR="./MP2_build/"
    mkdir ${LAYERS_DIR}
    cd ${LAYERS_DIR}
    echo  "repo sync in dir"`pwd`
    repo init -u https://github.com/STMicroelectronics/oe-manifest.git -b refs/tags/openstlinux-6.6-yocto-scarthgap-mpu-v25.06.11
    repo sync
    cd -
fi

#Copy igtw1 recipe
if [ -d "${LAYERS_DIR}layers/meta-st-stm32mp-igtw1" ]; then
    echo "***WARNING: layers/meta-st-stm32mp-igtw1 already exists. not copying, remove manually if want to copy***"
else
    echo "copying meta-st-stm32mp-igtw1 layer"
    cp -r meta-st-stm32mp-igtw1/ ${LAYERS_DIR}layers/meta-st/
fi

#Download QT recipes

if [ -d "${LAYERS_DIR}layers/meta-st/meta-st-x-linux-qt" ]; then
    echo "***WARNING: layers/meta-st/meta-st-x-linux-qt exists. not cloning, remove manually for fresh clone***"
else
    echo "Cloning meta-st-x-linux-qt"
    git clone -b v2.1.0 https://github.com/STMicroelectronics/meta-st-x-linux-qt.git ${LAYERS_DIR}layers/meta-st/meta-st-x-linux-qt
fi

if [ -d "${LAYERS_DIR}layers/meta-qt6" ]; then
    echo "***WARNING: layers/meta-qt6 exists. not cloning, remove manually for fresh clone***"
else
    echo "Cloning meta-qt6"
    git clone -b 6.6.3 https://code.qt.io/yocto/meta-qt6.git ${LAYERS_DIR}layers/meta-qt6
fi

BBFILE_PYQT6="${LAYERS_DIR}layers/meta-qt6/recipes-python/pyqt6/python3-pyqt6_6.6.1.bb"

if [ -f "${LAYERS_DIR}layers/meta-qt6/.igtw1_patch" ]; then
    echo "Already applied patch for widgets, not applying again"
else
    sed -i '/QtSql \\/a\    QtWidgets \\' "$BBFILE_PYQT6"
    touch ${LAYERS_DIR}layers/meta-qt6/.igtw1_patch
fi


BBAPPEND_qtbase="${LAYERS_DIR}layers/meta-st/meta-st-x-linux-qt/recipes-qt/qt6/qtbase_git.bbappend"
BBAPPEND_qtbase_dir="${LAYERS_DIR}layers/meta-st/meta-st-x-linux-qt/recipes-qt/qt6/"


if [ -f "${BBAPPEND_qtbase_dir}.igtw1_patch" ]; then
    echo "Already applied patch for widgets, not applying again"
else
    sed -i '/linuxfb \\/a\    widgets \\' "$BBAPPEND_qtbase"
    touch ${BBAPPEND_qtbase_dir}.igtw1_patch
fi

QT_LAYER_CONF_IGTW1="layers/meta-st/meta-st-x-linux-qt/conf/layer.conf"

# Replace version 6.0 with 6.1 for ST_OSTL_COMPATIBILITY_VERSION_stm-st-stm32mp
sed -i -E 's/(ST_OSTL_COMPATIBILITY_VERSION_stm-st-stm32mp = ")(6\.0)"/\16.1"/' "${LAYERS_DIR}${QT_LAYER_CONF_IGTW1}"


#Integration Done, lets start with Build Process
echo "we are Starting Build now"
chmod +x ./x-linux-igtw1_build.sh
./x-linux-igtw1_build.sh



