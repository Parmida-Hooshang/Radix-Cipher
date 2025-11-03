#include "header.hpp"

int remove_padding(unsigned long long int &num)
{
    int cnt = 0;
    while (true) {
        cnt++;
        if (num % 2 == 1) {
            num /= 2;
            break;
        }
        else
            num /= 2;
    }
    return cnt;
}

void decrypt(string &encrypted_path, string &decrypted_path)
{
    cout << "Initialize decryption..." << endl;

    long long int max_num_digits = ceil(32.0 / log2(KEY));
    int crypto_block_size = ceil(max_num_digits * log2(KEY));

    unsigned char byte;
    int cnt = 0;
    unsigned long long int num = 0, tmp;
    vector<int> coef;
    vector<bool> buffer;

    ifstream encrypted(encrypted_path, ios::binary);
    while (encrypted.read(reinterpret_cast<char *>(&byte), 1)) {
        num <<= 8;
        num |= static_cast<unsigned char>(byte);
        cnt += 8;

        if (cnt >= crypto_block_size) {
            tmp = num & ((1LL << (cnt - crypto_block_size)) - 1);
            num >>= (cnt - crypto_block_size);

            num_to_coefs(num, max_num_digits, KEY, coef);
            affine_coefs_decrypt(coef, KEY);
            num = coefs_to_num(coef, KEY);

            // I need to see if this is the last block
            // I shouldn't write the last block yet because it is padded
            streampos current_position = encrypted.tellg();
            encrypted.seekg(0, ios::end);
            streampos end_position = encrypted.tellg();
            streamsize remaining_bytes = end_position - current_position;
            encrypted.seekg(current_position, ios::beg);

            if (remaining_bytes >= (crypto_block_size / 8)) {
                add_to_buffer_and_write(num, BLOCK_SIZE * 8, buffer, decrypted_path);
                cnt -= crypto_block_size;
                num = tmp;
            }
            else
                break;
        }
    }

    int padding_size = remove_padding(num);
    if (padding_size != BLOCK_SIZE * 8)
        add_to_buffer_and_write(num, BLOCK_SIZE * 8 - padding_size, buffer, decrypted_path);

    encrypted.close();
}