#include <iostream>
#include <fstream>
#include <string>

using namespace std;

int main() {
    fstream file("fruit.txt", ios::in | ios::out | ios::app);

    if (!file) {
        cout << "Error opening file!" << endl;
        return 1;
    }

    string line;
    while (getline(file, line)) {
        cout << line << endl;
    }

    file.clear();
    file << "\nFresh Fruits";
    file.close();

    return 0;
}
