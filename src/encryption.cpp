#include "header.hpp"

void encrypt(string &plain_path, string &encrypted_path)
{
    cout << "Initialize encryption..." << endl;

    long long int max_num_digits = ceil(32.0 / log2(KEY));
    int crypto_block_size = ceil(max_num_digits * log2(KEY));

    char block[BLOCK_SIZE];
    unsigned long long int num;
    vector<int> coef;
    vector<bool> buffer;

    ifstream plain(plain_path, ios::binary);
    while (plain.read(block, BLOCK_SIZE)) {
        num = 0;
        for (int i = 0; i < BLOCK_SIZE; i++) {
            num <<= 8;
            num |= static_cast<unsigned char>(block[i]);
        }

        num_to_coefs(num, max_num_digits, KEY, coef);
        affine_coefs_encrypt(coef, KEY);
        long long int encrypted = coefs_to_num(coef, KEY);

        add_to_buffer_and_write(encrypted, crypto_block_size, buffer, encrypted_path);
    }

    int rest = plain.gcount();
    num = 0;
    for (int i = 0; i < rest; i++) {
        num <<= 8;
        num |= static_cast<unsigned char>(block[i]);
    }

    unsigned long long int pad = (1LL << ((4 - rest) * 8 - 1));
    num <<= (4 - rest) * 8;
    num |= pad;

    num_to_coefs(num, max_num_digits, KEY, coef);
    affine_coefs_encrypt(coef, KEY);
    long long int encrypted = coefs_to_num(coef, KEY);

    add_to_buffer_and_write(encrypted, crypto_block_size, buffer, encrypted_path);

    // byte-align the buffer and write it
    commit_buffer(buffer, encrypted_path);

    plain.close();
}
