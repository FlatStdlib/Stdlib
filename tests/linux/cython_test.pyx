#
# cython --embed -3 tests/linux/cython_test.pyx -o main.c
# gcc main.c -o main $(python3-config --cflags --ldflags --embed) -lfsl
# ./main
#

import requests

cdef extern from "fsl.h":
    void println(char *) 

class _test:
    def hello():
        println(b"hello")

def main():
    _test.hello();
    print(requests.get("https://api.ipify.org").text)

main()