#include <iostream>
#include <fstream>
#include <string>
#include <vector>

using namespace std;

struct Person {
    string name;
    int age;
};

int main() {
    int n;
    cout << "Enter number of persons: ";
    cin >> n;

    ofstream outFile("persons.txt");
    if (!outFile) {
        cout << "Error opening file!" << endl;
        return 1;
    }

    for (int i = 0; i < n; i++) {
        Person p;
        cout << "Enter name and age for person " << i + 1 << ": ";
        cin >> p.name >> p.age;
        outFile << p.name << " " << p.age << endl;
    }
    outFile.close();

    ifstream inFile("persons.txt");
    if (!inFile) {
        cout << "Error reading file!" << endl;
        return 1;
    }

    vector<Person> persons;
    Person temp;
    while (inFile >> temp.name >> temp.age) {
        persons.push_back(temp);
    }
    inFile.close();

    if (persons.empty()) {
        cout << "No data found in file!" << endl;
        return 0;
    }

    Person younger = persons[0];
    Person older = persons[0];

    for (size_t i = 1; i < persons.size(); i++) {
        if (persons[i].age < younger.age) {
            younger = persons[i];
        }
        if (persons[i].age > older.age) {
            older = persons[i];
        }
    }

    ofstream resFile("results.txt");
    if (!resFile) {
        cout << "Error creating results file!" << endl;
        return 1;
    }

    resFile << "Younger Person: " << younger.name << " (" << younger.age << ")" << endl;
    resFile << "Older Person: " << older.name << " (" << older.age << ")" << endl;
    resFile.close();

    return 0;
}
