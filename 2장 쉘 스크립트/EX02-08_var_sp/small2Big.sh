#!/bin/bash

value=$1
value2=$(echo ${value} | tr [a-z] [A-Z])
echo ${value2}