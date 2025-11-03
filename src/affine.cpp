#include "header.hpp"


void num_to_coefs(long long int n, int digits, int base, vector<int> &coef)
{
    coef.clear();

    while (digits--) {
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