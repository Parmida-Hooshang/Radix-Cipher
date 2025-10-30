#include "header.hpp"
#include <algorithm>
#include <vector>

void num_to_coefs(int n, int base, vector<int> &coef)
{
    coef.clear();

    while (n) {
        coef.push_back(n % base);
        n /= base;
    }

    reverse(coef.begin(), coef.end());
}

long long int coefs_to_num(vector<int> &coef, int base)
{
    long long int res = 0;
    for (int x : coef) {
        res *= base;
        res += x;
    }

    return res;
}

void affine_coefs_encrypt(vector<int> &coef, int base)
{
    vector<int> tmp;
    for (int x : coef) {
        x = (base - 1) * x + base / 2;
        x %= base;
        tmp.push_back(x);
    }
    coef = tmp;
}

void affine_coefs_decrypt(vector<int> &coef, int base)
{
    vector<int> tmp;
    for (int y : coef) {
        y = (-1) * (y - base / 2);
        y = (y + base) % base;
        tmp.push_back(y);
    }
    coef = tmp;
}

void encrypt(ifstream &plain, ofstream &encrypted)
{
    cout << "Initialize encryption..." << endl;
    char block[BLOCK_SIZE];
    int num;
    vector<int> coef;
    while (plain.read(block, BLOCK_SIZE)) {
        num = 0;
        for (int i = 0; i < BLOCK_SIZE; i++) {
            num <<= 8;
            num |= block[i];
        }

        // TESTING
        num_to_coefs(num, KEY, coef);
        affine_coefs_encrypt(coef, KEY);
        long long int encrypted = coefs_to_num(coef, KEY);
        num_to_coefs(encrypted,KEY, coef);
        affine_coefs_decrypt(coef,KEY);
        
        cout<<encrypted<<" ---> "<<coefs_to_num(coef,KEY)<<endl;

    }
}

void decrypt(ifstream &encrypted, ofstream &decrypted)
{
    cout << "Initialize decryption..." << endl;
}