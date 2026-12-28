#/bin/bash

P=argus

cc370 ${P}.c tiny-json.c utils.c config.c -o $P -flinker-output=xmit -Wl,--blocksize,6144
rc=$?

if (( rc != 0 )); then
    echo "Failed with exit code $rc"
    exit "$rc"
fi

upload-ld370.py --dsn wegscd.linklib --xmit $P.xmit --out ${P}_out.jcl
ncat --send-only -w1 localhost 33506 < ${P}_out.jcl
