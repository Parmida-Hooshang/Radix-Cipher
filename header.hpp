#include <fstream>
#include <iostream>

using namespace std;

const int KEY = 12;
const int BLOCK_SIZE = 4;

enum operation {
    ENCRYPT,
    DECRYPT
};

void encrypt(string &, string &);
void decrypt(string &, string &);