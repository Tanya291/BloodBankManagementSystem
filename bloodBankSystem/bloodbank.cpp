#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
using namespace std;

// =================== Donor Class ===================
class Donor {
    string name, gender, bloodGroup, contact;
    int age;

public:
    void input() {
        cin.ignore();
        cout << "Enter Name: ";
        getline(cin, name);
        cout << "Enter Age: ";
        cin >> age;
        cin.ignore();
        cout << "Enter Gender: ";
        getline(cin, gender);
        cout << "Enter Blood Group: ";
        getline(cin, bloodGroup);
        cout << "Enter Contact: ";
        getline(cin, contact);
    }

    void display() {
        cout << "Name       : " << name << "\n";
        cout << "Age        : " << age << "\n";
        cout << "Gender     : " << gender << "\n";
        cout << "Blood Group: " << bloodGroup << "\n";
        cout << "Contact    : " << contact << "\n";
    }

    string getBloodGroup() { return bloodGroup; }
    string getName() { return name; }
    int getAge() { return age; }
    string getGender() { return gender; }
    string getContact() { return contact; }

    string toFileString() {
        return name + "," + to_string(age) + "," + gender + "," + bloodGroup + "," + contact;
    }

    void fromFileString(const string& line) {
        stringstream ss(line);
        getline(ss, name, ',');
        string ageStr;
        getline(ss, ageStr, ',');
        age = stoi(ageStr);
        getline(ss, gender, ',');
        getline(ss, bloodGroup, ',');
        getline(ss, contact, ',');
    }
};

// =================== Functions ===================
void addDonor() {
    Donor d;
    d.input();

    ofstream fout("donors.txt", ios::app);
    fout << d.toFileString() << "\n";
    fout.close();

    cout << "✅ Donor added successfully!\n";
}

void viewDonors() {
    ifstream fin("donors.txt");
    string line;
    int count = 0;

    cout << "\n--- All Donors ---\n";
    while(getline(fin, line)) {
        Donor d;
        d.fromFileString(line);
        count++;
        cout << "\nDonor " << count << ":\n";
        d.display();
    }

    if(count == 0) cout << "No donors found.\n";
    fin.close();
}

void searchDonor() {
    string searchBG;
    cin.ignore();
    cout << "Enter Blood Group to search: ";
    getline(cin, searchBG);

    ifstream fin("donors.txt");
    string line;
    bool found = false;

    while(getline(fin, line)) {
        Donor d;
        d.fromFileString(line);
        if(d.getBloodGroup() == searchBG) {
            cout << "\n--- Donor Found ---\n";
            d.display();
            found = true;
        }
    }

    if(!found) cout << "No donor found with blood group " << searchBG << ".\n";
    fin.close();
}

void updateDonor() {
    string searchName;
    cin.ignore();
    cout << "Enter Donor Name to update: ";
    getline(cin, searchName);

    ifstream fin("donors.txt");
    ofstream fout("temp.txt");
    string line;
    bool found = false;

    while(getline(fin, line)) {
        Donor d;
        d.fromFileString(line);
        if(d.getName() == searchName) {
            cout << "Updating donor: " << d.getName() << "\n";
            Donor newD;
            newD.input();
            fout << newD.toFileString() << "\n";
            found = true;
        } else {
            fout << line << "\n";
        }
    }

    fin.close();
    fout.close();
    remove("donors.txt");
    rename("temp.txt", "donors.txt");

    if(found)
        cout << "✅ Donor updated successfully!\n";
    else
        cout << "❌ Donor not found!\n";
}

void deleteDonor() {
    string searchName;
    cin.ignore();
    cout << "Enter Donor Name to delete: ";
    getline(cin, searchName);

    ifstream fin("donors.txt");
    ofstream fout("temp.txt");
    string line;
    bool found = false;

    while(getline(fin, line)) {
        Donor d;
        d.fromFileString(line);
        if(d.getName() == searchName) {
            cout << "Deleting donor: " << d.getName() << "\n";
            found = true;
            continue; // skip this donor
        }
        fout << line << "\n";
    }

    fin.close();
    fout.close();
    remove("donors.txt");
    rename("temp.txt", "donors.txt");

    if(found)
        cout << "✅ Donor deleted successfully!\n";
    else
        cout << "❌ Donor not found!\n";
}

// =================== Panels ===================
void adminPanel() {
    int choice;
    do {
        cout << "\n--- Admin Panel ---\n";
        cout << "1. Add Donor\n2. View Donors\n3. Search Donor\n4. Update Donor\n5. Delete Donor\n6. Back\n";
        cout << "Enter choice: ";
        cin >> choice;

        switch(choice) {
            case 1: addDonor(); break;
            case 2: viewDonors(); break;
            case 3: searchDonor(); break;
            case 4: updateDonor(); break;
            case 5: deleteDonor(); break;
            case 6: cout << "Returning to main menu...\n"; break;
            default: cout << "Invalid choice!\n";
        }
    } while(choice != 6);
}

void userPanel() {
    int choice;
    do {
        cout << "\n--- User Panel ---\n1. Search Donor by Blood Group\n2. Back\nEnter choice: ";
        cin >> choice;

        switch(choice) {
            case 1: searchDonor(); break;
            case 2: cout << "Returning to main menu...\n"; break;
            default: cout << "Invalid choice!\n";
        }
    } while(choice != 2);
}

// =================== Main ===================
int main() {
    int choice;
    do {
        cout << "\n===== Blood Bank Management System =====\n";
        cout << "1. Admin Panel\n2. User Panel\n3. Exit\nEnter choice: ";
        cin >> choice;

        switch(choice) {
            case 1: adminPanel(); break;
            case 2: userPanel(); break;
            case 3: cout << "Exiting program...\n"; break;
            default: cout << "Invalid choice!\n";
        }
    } while(choice != 3);

    return 0;
}
