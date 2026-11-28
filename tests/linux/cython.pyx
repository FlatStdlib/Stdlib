import requests

cdef extern from "fsl.h":
    void println(char *) 

class dickhead:
    def hello_dick():
        println(b"lol")

def main():
    print(requests.get("https://api.ipify.org").text)

main()