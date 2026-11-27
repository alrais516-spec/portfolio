#include <iostream>
#include <fstream>
#include <cstdio>
#include <string>

using namespace std;

int main() {
    const string filename = "grades.txt";
    const string tempFilename = "temp.txt";

    ofstream outFile(filename);
    if (!outFile) {
        cerr << "Error: Could not open " << filename << " for writing." << endl;
        return 1;
    }

    int grade;
    cout << "Enter 5 integer grades:" << endl;
    for (int i = 0; i < 5; ++i) {
        if (!(cin >> grade)) {
            cerr << "Error: Invalid integer input." << endl;
            outFile.close();
            return 1;
        }
        outFile << grade << "\n";
    }
    outFile.close();

    ifstream inFile(filename);
    if (!inFile) {
        cerr << "Error: Could not open " << filename << " for reading." << endl;
        return 1;
    }

    cout << "\nGrades in " << filename << ":" << endl;
    while (inFile >> grade) {
        cout << grade << endl;
    }

    if (inFile.bad() || (!inFile.eof() && inFile.fail())) {
        cerr << "Error: Failed while reading " << filename << "." << endl;
        inFile.close();
        return 1;
    }
    inFile.close();

    int targetGrade;
    cout << "\nEnter a grade to delete: ";
    if (!(cin >> targetGrade)) {
        cerr << "Error: Invalid grade input." << endl;
        return 1;
    }

    ifstream readFile(filename);
    if (!readFile) {
        cerr << "Error: Could not reopen " << filename << "." << endl;
        return 1;
    }

    ofstream tempFile(tempFilename);
    if (!tempFile) {
        cerr << "Error: Could not create temporary file " << tempFilename << "." << endl;
        readFile.close();
        return 1;
    }

    bool found = false;
    while (readFile >> grade) {
        if (grade == targetGrade) {
            found = true;
            continue;
        }
        tempFile << grade << "\n";
    }

    if (readFile.bad() || (!readFile.eof() && readFile.fail())) {
        cerr << "Error: Failed while reading during deletion." << endl;
        readFile.close();
        tempFile.close();
        remove(tempFilename.c_str());
        return 1;
    }

    readFile.close();
    tempFile.close();

    if (!found) {
        cerr << "Error: Grade " << targetGrade << " was not found in " << filename << "." << endl;
        remove(tempFilename.c_str());
        return 1;
    }

    if (remove(filename.c_str()) != 0) {
        cerr << "Error: Could not delete original file " << filename << "." << endl;
        remove(tempFilename.c_str());
        return 1;
    }

    if (rename(tempFilename.c_str(), filename.c_str()) != 0) {
        cerr << "Error: Could not rename temporary file to " << filename << "." << endl;
        return 1;
    }

    cout << "Success: Grade " << targetGrade << " deleted and " << filename << " updated." << endl;
    return 0;
}
