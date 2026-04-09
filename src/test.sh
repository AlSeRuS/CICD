#!/bin/bash

count=$(cat changes.diff | wc -l)
if [[ $count != 0 ]]; then
    echo "TEST FAIL"
    exit 1
else
    echo "TEST SUCCESS"
    exit 0
fi