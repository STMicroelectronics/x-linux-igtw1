#!/bin/bash

# Copyright (c) 2025 STMicroelectronics. All rights reserved.
#
# This software component is licensed by ST under BSD 3-Clause license,
# the "License"; You may not use this file except in compliance with the
# License. You may obtain a copy of the License at:
#                     opensource.org/licenses/BSD-3-Clause

# Host to ping
HOST="google.com"

# Number of ping attempts
COUNT=2

# Ping the host
if ping -c $COUNT $HOST > /dev/null 2>&1
then
    echo "Ping to $HOST is working."
else
    echo "**********************************************"
    echo "ERROR:Ping to $HOST failed."
    echo "this scripts requires Internet Connection"
    echo "**********************************************"
    exit
fi


OUTPUT=$(sudo apt-get update 2>&1)

if echo "$OUTPUT" | grep -q "Err:"; then
    echo "apt-get update encountered errors:"
    echo "$OUTPUT" | grep "Err:"
else
    echo "apt-get update completed successfully."
fi


# List of packages to install
PACKAGES=(
	nodejs-npm
	packagegroup-core-buildessential
        python3-pip
)  # Add or remove package names as needed

for pkg in "${PACKAGES[@]}"
do
    echo "Installing $pkg..."
    if sudo apt-get install -y "$pkg" > /dev/null 2>&1
    then
        echo "SUCCESS: $pkg installed successfully."
    else
        echo "ERROR: Failed to install $pkg."
    fi
done


cd ~/.node-red/

# List of npm packages to install
PACKAGES=(
        node-red-contrib-modbus
        node-red-dashboard
        node-red-node-serialport
        node-red-contrib-can
        red-contrib-socketcan 
        node-red-contrib-socketcan
        node-red-contrib-ui-led2
)

for pkg in "${PACKAGES[@]}"
do
    echo "Installing $pkg..."
    npm install "$pkg" 
done


# List of pip packages to install
PIP_PACKAGES=(
        pyserial
)
for pip_pkg in "${PIP_PACKAGES[@]}"
do
    echo "Installing $pip_pkg..."
    pip3 install "$pip_pkg" 
done



#copy flows.json  settings.js

cp -r /usr/gateway_demo/settings.js /home/root/.node-red/
#cp -r /usr/gateway_demo/settings.js /home/weston/.node-red/
#chown weston:weston /home/weston/.node_red/settings.js

cp -r /usr/gateway_demo/flows.json /home/root/.node-red/
#cp -r /usr/gateway_demo/flows.json /home/weston/.node-red/
#chown weston:weston /home/weston/.node_red/flows.json
systemctl daemon-reload
systemctl enable canbus_config
systemctl start canbus_config
systemctl restart node-red
