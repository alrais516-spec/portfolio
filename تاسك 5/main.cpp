#include <iostream>
#include <fstream>
#include <cstring>

using namespace std;

struct Student {
    char name[20];
    int id;
    float grade;
    char delim;
};

int main() {
    ofstream outFile("students.txt", ios::app);
    if (!outFile) {
        cout << "Error opening file!" << endl;
        return 1;
    }

    char choice = 'y';
    while (choice == 'y' || choice == 'Y') {
        Student s;
        s.delim = '$';

        cin.ignore();
        cout << "Enter student name: ";
        cin.getline(s.name, 20);

        cout << "Enter student ID: ";
        cin >> s.id;

        cout << "Enter student grade: ";
        cin >> s.grade;

        outFile << s.name << ", " << s.id << ", " << s.grade << " " << s.delim << endl;

        cout << "Add another record? (y/n): ";
        cin >> choice;
    }

    outFile.close();
    return 0;
}
