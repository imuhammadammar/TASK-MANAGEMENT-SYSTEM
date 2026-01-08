#include <iostream>
#include <fstream>
#include <string>

using namespace std;

void addTasks() {
    int id;
    string name, deadline, grades;
    int totaltasks;

    cout << "\tWELCOME TO ADD TASKS" << endl;
    cout << "____________________________________" << endl;

    cout << "Enter the total number of tasks to be added: ";
    cin >> totaltasks;
    cin.ignore();

    ofstream file("tasks1.txt", ios::app);
    if (!file) {
        cout << "FILE COULD NOT BE OPENED" << endl;
        return;
    }

    for (int i = 1; i <= totaltasks; i++) {
        cout << "\nPlease enter the ID: ";
        cin >> id;
        cin.ignore();

        cout << "Please enter the task name: ";
        getline(cin, name);

        cout << "Enter grades: ";
        getline(cin, grades);

        cout << "Please enter the deadline (MM/DD/YYYY): ";
        getline(cin, deadline);

        file << id << "," << name << "," << grades << "," << deadline << endl;
    }

    file.close();
    cout << "\nTask(s) added successfully!" << endl;
}

void displayTasks() {
    ifstream readFile("tasks1.txt");
    if (!readFile) {
        cout << "ERROR OPENING FILE" << endl;
        return;
    }

    string line;
    cout << "\nALL TASKS:" << endl;
    cout << "----------------------------------" << endl;
    while (getline(readFile, line)) {
        cout << line << endl;
    }
    cout << "----------------------------------" << endl;

    readFile.close();
}

void searchByTask() {
    ifstream file("tasks1.txt");
    if (!file) {
        cout << "File not found" << endl;
        return;
    }

    cin.ignore();
    string taskname, line;
    bool found = false;

    cout << "Enter task name to search record: ";
    getline(cin, taskname);

    while (getline(file, line)) {
        if (line.find(taskname) != string::npos) {
            cout << "\nRECORD FOUND:" << endl;
            cout << line << endl;
            found = true;
        }
    }

    if (!found) {
        cout << "Record not found!" << endl;
    }

    file.close();
}

void deleteByID() {
    ifstream file("tasks1.txt");
    if (!file) {
        cout << "File not found" << endl;
        return;
    }

    cin.ignore();
    string searchId, line;
    bool found = false;

    cout << "Enter ID to delete record: ";
    getline(cin, searchId);

    ofstream tempFile("temp.txt");

    while (getline(file, line)) {
        if (line.find(searchId) != string::npos) {
            cout << "Deleted record: " << line << endl;
            found = true;
            continue;
        }
        tempFile << line << endl;
    }

    file.close();
    tempFile.close();

    if (!found) {
        cout << "Record not found." << endl;
        remove("temp.txt");
    } else {
        remove("tasks1.txt");
        rename("temp.txt", "tasks1.txt");
    }
}

int main() {
    int option;

    do {
        cout << "\n\tWELCOME TO TASK MANAGEMENT SYSTEM" << endl;
        cout << "__________________________________" << endl;
        cout << "1. Add tasks" << endl;
        cout << "2. View all tasks" << endl;
        cout << "3. Search task by name" << endl;
        cout << "4. Delete a task" << endl;
        cout << "5. Exit" << endl;
        cout << "__________________________________" << endl;
        cout << "Choose an option: ";
        cin >> option;

        switch (option) {
            case 1: addTasks(); break;
            case 2: displayTasks(); break;
            case 3: searchByTask(); break;
            case 4: deleteByID(); break;
            case 5: cout << "Exiting program..." << endl; break;
            default: cout << "Please enter a valid number!" << endl;
        }
    } while (option != 5);

    return 0;
}
