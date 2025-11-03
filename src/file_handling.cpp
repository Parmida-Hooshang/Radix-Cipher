#include "header.hpp"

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
        unsigned char byte = 0;
        for (int i = k * 8; i < (k + 1) * 8; i++) {
            byte <<= 1;
            byte |= static_cast<unsigned char>(buffer[i]);
        }
        encrypted.write(reinterpret_cast<const char *>(&byte), 1);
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
        unsigned char byte = 0;
        for (int i = k * 8; i < (k + 1) * 8; i++) {
            byte <<= 1;
            byte |= static_cast<unsigned char>(buffer[i]);
        }
        encrypted.write(reinterpret_cast<const char *>(&byte), 1);
    }
    encrypted.close();
}
