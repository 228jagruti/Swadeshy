#include <iostream>
#include <fstream>
#include <string>
#include <string.h>
#include<cstring>

using namespace std;

class Student {
public:
  char name[20];
  int roll;

  void accept();
  void display();
};

void Student::accept() {
  cout << "Enter name of student: " << endl;
  cin >> name;
  cout << "Enter roll number of student: " << endl;
  cin >> roll;
}

void Student::display() {
  cout << "Name of Student is: " << name << endl;
  cout << "Roll NO. of student is: " << roll << endl;
}

int main() {
  int ch;
  int limit;
  cout << "Enter the total number of students: " << endl;
  cin >> limit;

  Student *students = new Student[limit];

  fstream file("data.txt", ios::in | ios::out | ios::binary);

  do {
    cout << "1. Store  2. Display  3. Search  4. Modify  5. Exit" << endl;
    cin >> ch;

    switch (ch) {
      case 1:
        cout << "Enter the Name and Roll No." << endl;
        for (int i = 0; i < limit; i++) {
          students[i].accept();
          file.write((char *)&students[i], sizeof(students[i]));
        }
        break;
      case 2:
        cout << "Stored information are" << endl;
        for (int i = 0; i < limit; i++) {
          file.read((char *)&students[i], sizeof(students[i]));
          students[i].display();
        }
        break;
      case 3:
        char ch1;
        cout << "a. By Name   b. By Roll No." << endl;
        cin >> ch1;


        switch (ch1) {
          case a:
            string name1;
            cout << "Enter the Name: " << endl;
            cin >> name1;

            for (int i = 0; i < limit; i++) {
              file.read((char *)&students[i], sizeof(students[i]));
              if (strcmp(students[i].name, name1.c_str()) == 0) {
                cout << students[i].roll << endl;
              }
            }
            break;
          case b:
            int roll1;
            cout << "Enter Roll No. of Student" << endl;
            cin >> roll1;

            for (int i = 0; i < limit; i++) {
              file.read((char *)&students[i], sizeof(students[i]));
              if (students[i].roll == roll1) {
                cout << students[i].name << endl;
              }
            }
            break;
        }
        break;
      case 4:
        int roll2;
        cout << "Enter the old Roll No. which you want to modify" << endl;
        cin >> roll2;

        for (int i = 0; i < limit; i++) {
          file.read((char *)&students[i], sizeof(students[i]));
          if (students[i].roll == roll2) {
            cout << "Enter new Roll No. : " << endl;
            cin >> roll2;
            students[i].roll = roll2;
            file.write((char *)&students[i], sizeof(students[i]));
          }
        }
        break;
    }
  } while (ch != 5);

  delete[] students;

  return 0;
}
