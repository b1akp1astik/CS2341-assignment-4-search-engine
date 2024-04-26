#!/bin/bash
echo BUILDING AND RUNNING SEARCH ENGINE

cd build || exit
cmake ..
make
clear
./supersearch ../../us-financial-news-articles/