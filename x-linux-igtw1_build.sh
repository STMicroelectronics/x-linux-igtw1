#!/bin/bash
# Copyright (c) 2025 STMicroelectronics. All rights reserved.
#
# This software component is licensed by ST under BSD 3-Clause license,
# the "License"; You may not use this file except in compliance with the
# License. You may obtain a copy of the License at:
#                     opensource.org/licenses/BSD-3-Clause

LAYERS_DIR=""
SHELL_IGTW1_DIR=`pwd`

if [ -d "layers" ] && [ -d "layers/meta-st" ]; then
    LAYERS_DIR="./"
    echo "layers dir found, starting integration"
elif [ -d "../layers" ] && [ -d "../layers/meta-st" ]; then
    LAYERS_DIR="../"
    echo "layers dir found, starting integration"
elif [ -d "MP2_build/layers" ] && [ -d "MP2_build/layers/meta-st" ]; then
    LAYERS_DIR="MP2_build/"
    echo "layers dir found, starting integration"
else
    echo "some issue occured.can move this build file to project directory and run only this"
    exit
fi

echo "LAYERS DIR: ${LAYERS_DIR}"
echo "SHELL_IGTW1_DIR=${SHELL_IGTW1_DIR}"
IGTW1_BUILD_DIR=${SHELL_IGTW1_DIR}/${LAYERS_DIR}build-openstlinuxweston-stm32mp2

if [ -d "${LAYERS_DIR}build-openstlinuxweston-stm32mp2" ]; then
   echo "build directory already created"
   cd ${LAYERS_DIR}
else
    cd ${LAYERS_DIR}
    DISTRO=openstlinux-weston MACHINE=stm32mp2 BSP_DEPENDENCY="layers/meta-qt6 layers/meta-st/meta-st-x-linux-qt" source layers/meta-st/scripts/envsetup.sh
fi

cd ${SHELL_IGTW1_DIR}/${LAYERS_DIR}
source layers/meta-st/scripts/envsetup.sh
cd ${IGTW1_BUILD_DIR}/

if [ -f ".igtw1_layers_added" ]; then
    echo "INFO:IGTW1 layers already added, continue to build"
else
    echo "Adding IGTW1 and dependency layers"
    bitbake-layers add-layer ../layers/meta-qt6 ../layers/meta-st/meta-st-x-linux-qt 
    bitbake-layers add-layer ../layers/meta-st/meta-st-stm32mp-igtw1/meta-igtw1
    bitbake-layers add-layer ../layers/meta-st/meta-st-stm32mp-igtw1/meta-node-red
    touch .igtw1_layers_added

fi

if [ -f ".igtw1_conf_added" ]; then
    echo "Info:conf already conf/local.conf updated"
else
   cat ${SHELL_IGTW1_DIR}/x-linux-igtw1_conf_append.txt >> conf/local.conf
   touch .igtw1_conf_added
fi

bitbake st-image-qt package-index
