#!/bin/bash

sudo rmmod enigma_driver
sudo insmod enigma_driver.ko
sudo chmod 666 /dev/enigma
