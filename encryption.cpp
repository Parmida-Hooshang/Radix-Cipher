#include "header.hpp"
#include <algorithm>
#include <vector>
#include <math.h>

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

void add_to_buffer_and_write(unsigned long long int num, int block_size, vector<bool> &buffer, string &encrypted_path)
{
    vector<bool> binary;
    while (num) {
        binary.push_back(num % 2);
        num /= 2;
    }

    while ((int)binary.size() < block_size) {
        binary.push_back(0);
    }

    reverse(binary.begin(), binary.end());
    for (bool bit : binary) {
        buffer.push_back(bit);
    }

    int bytes = ((int)buffer.size() / 8);
    ofstream encrypted(encrypted_path, ios::binary | ios::app);
    for (int k = 0; k < bytes; k++) {
        char byte = 0;
        for (int i = k * 8; i < (k + 1) * 8; i++) {
            byte <<= 1;
            byte |= buffer[i];
        }
        cout << byte << " --- \n";
        encrypted.write(&byte, 1);
    }
    encrypted.close();

    // make a copy of the bits that haven't been written to the file yet
    binary.clear();
    for (int i = bytes * 8; i < (int)buffer.size(); i++) {
        binary.push_back(buffer[i]);
    }

    // buffer should contain only the bits that haven't been written yet
    buffer.clear();
    for (bool bit : binary) {
        buffer.push_back(bit);
    }
}

void commit_buffer(vector<bool> &buffer, string &encrypted_path)
{
    while ((int)buffer.size() % 8 != 0) {
        buffer.push_back(0);
    }

    ofstream encrypted(encrypted_path, ios::binary | ios::app);
    for (int k = 0; k < (int)buffer.size() / 8; k++) {
        char byte = 0;
        for (int i = k * 8; i < (k + 1) * 8; i++) {
            byte <<= 1;
            byte |= buffer[i];
        }
        encrypted.write(&byte, 1);
    }
    encrypted.close();
}

void encrypt(string &plain_path, string &encrypted_path)
{
    cout << "Initialize encryption..." << endl;

    long long int max_num_digits = ceil(32.0 / log2(KEY));
    int crypto_block_size = ceil(max_num_digits * log2(KEY));

    char block[BLOCK_SIZE];
    int num;
    vector<int> coef;
    vector<bool> buffer;

    ifstream plain(plain_path, ios::binary);
    while (plain.read(block, BLOCK_SIZE)) {
        num = 0;
        for (int i = 0; i < BLOCK_SIZE; i++) {
            num <<= 8;
            num |= block[i];
        }

        num_to_coefs(num, KEY, coef);
        affine_coefs_encrypt(coef, KEY);
        long long int encrypted = coefs_to_num(coef, KEY);
        cout << encrypted << endl;
        add_to_buffer_and_write(encrypted, crypto_block_size, buffer, encrypted_path);
    }

    int rest = plain.gcount();
    num = 0;
    for (int i = 0; i < rest; i++) {
        num <<= 8;
        num |= block[i];
    }

    unsigned long long int pad = (1 << ((4 - rest) * 8 - 1));
    num = (num << ((4 - rest) * 8)) | pad;

    num_to_coefs(num, KEY, coef);
    affine_coefs_encrypt(coef, KEY);
    long long int encrypted = coefs_to_num(coef, KEY);

    add_to_buffer_and_write(encrypted, crypto_block_size, buffer, encrypted_path);

    // byte-align the buffer and write it
    commit_buffer(buffer, encrypted_path);

    plain.close();
}

void decrypt(string &encrypted_path, string &decrypted_path)
{
    cout << "Initialize decryption..." << endl;
}