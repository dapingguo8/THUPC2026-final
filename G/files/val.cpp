#include "testlib.h"

int main(int argc, char* argv[]) {
    registerValidation(argc, argv);
    int t=inf.readInt(1,50,"t");
    inf.readEoln();
    for (int i= 1; i <= t; i++){
        setTestCase(i);
        int n=inf.readInt(1,1'000'000'000,"n");
        inf.readSpace();
        inf.readInt(1,1'000'000'000,"k");
        inf.readSpace();
        inf.readInt(1,n,"s");
        inf.readEoln();
    }
    inf.readEof();
}