#include "header.hpp"

int KEY;

void help(bool file_issue = 0)
{
    cerr << "---------------------------------------------------------" << endl;
    cerr << "Usage: .\\main.exe key source_path destination_path operation" << endl;
    cerr << "operation is either 0 (encryption) or 1 (decryption)" << endl;
    cerr << "key is an integer between 2 and 31" << endl;
    if (file_issue)
        cerr << "File not found :(" << endl;
    cerr << "---------------------------------------------------------" << endl;
}

int main(int argc, char *argv[])
{
    if (argc != 5) {
        help();
        return 0;
    }

    string source_path = argv[2];
    string destination_path = argv[3];
    operation op;

    try {
        op = (operation)stoi(argv[4]);
        KEY = stoi(argv[1]);
    }
    catch (const exception &e) {
        help();
        return 0;
    }

    if (op > 1 || KEY < 2 || KEY > 31) {
        help();
        return 0;
    }

    ifstream source(source_path, ios::binary);
    ofstream destinatin(destination_path, ios::binary);

    if (!source || !destinatin) {
        help(true);
        return 0;
    }

    source.close();
    destinatin.clear();
    destinatin.close();

    if (op == ENCRYPT)
        encrypt(source_path, destination_path);
    else
        decrypt(source_path, destination_path);

    cout << "Operation performed successfully!" << endl;
    return 0;
}