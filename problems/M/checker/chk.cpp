#include "testlib.h"
#include <string>
#include <cctype>

int main(int argc, char *argv[]) {
    registerTestlibCmd(argc, argv);

    std::string s = ouf.readToken();
	if(s == "Mirror"){
		quitf(_ok, "Accepted");
	}
	else if(s == "Rorrim"){
		quitf(_ok, "Detpecca");
	}
	else quitf(_wa, "Wrong answer");
}
