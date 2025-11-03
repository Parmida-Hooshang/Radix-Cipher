#include <iostream>
#include <algorithm>
#include <fstream>
#include <math.h>
#include <vector>

using namespace std;

extern int KEY;
const int BLOCK_SIZE = 4;

enum operation {
    ENCRYPT,
    DECRYPT
};

void encrypt(string &, string &);
void decrypt(string &, string &);

void add_to_buffer_and_write(unsigned long long int, int, vector<bool> &, string &);
void commit_buffer(vector<bool> &, string &);
void num_to_coefs(long long int, int, int, vector<int> &);
long long int coefs_to_num(vector<int> &, int);
void affine_coefs_encrypt(vector<int> &, int);
void affine_coefs_decrypt(vector<int> &, int);
