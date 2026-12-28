#/bin/bash

P=argus

cc ${P}.c tiny-json.c utils.c config.c -o $P
