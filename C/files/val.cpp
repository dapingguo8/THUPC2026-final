#include "testlib.h"

const int N=5e6,V=1e8;
int main(int argc, char* argv[]) {
  registerValidation(argc, argv);
  int n = inf.readInt(1, N, "n");
  inf.readSpace();
  int k = inf.readInt(2, V, "k");
  inf.readEoln();

  for (int i = 0; i < n; i++) {
    int w = inf.readInt(1, V, "a_i");
    if(i<n-1)inf.readSpace();
  }
  inf.readEoln();

  inf.readEof();
}