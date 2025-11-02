#include "header.hpp"

void help(bool file_issue = 0)
{
    cerr << "---------------------------------------------------------" << endl;
    cerr << "Usage: .\\main.exe source_path destination_path operation" << endl;
    cerr << "operation is either 0 (encryption) or 1 (decryption)" << endl;
    if (file_issue)
        cerr << "File not found :(" << endl;
    cerr << "---------------------------------------------------------" << endl;
}

int main(int argc, char *argv[])
{
    if (argc != 4) {
        help();
        return 0;
    }

    string source_path = argv[1];
    string destination_path = argv[2];
    operation op;

    try {
        op = (operation)stoi(argv[3]);
    }
    catch (const exception &e) {
        help();
        return 0;
    }

    if (op > 1) {
        help();
        return 0;
    }

    // cout << "The arguments are A-OK!" << endl;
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


    cout<<"Operation performed successfully!"<<endl;
    return 0;
}