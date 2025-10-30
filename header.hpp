#include <fstream>
#include <iostream>

using namespace std;

const int KEY = 7;
const int BLOCK_SIZE = 4;

enum operation {
    ENCRYPT,
    DECRYPT
};

void encrypt(ifstream &, ofstream &);
void decrypt(ifstream &, ofstream &);