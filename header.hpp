#include <fstream>
#include <iostream>

using namespace std;

extern int KEY;
const int BLOCK_SIZE = 4;

enum operation {
    ENCRYPT,
    DECRYPT
};

void encrypt(string &, string &);
void decrypt(string &, string &);