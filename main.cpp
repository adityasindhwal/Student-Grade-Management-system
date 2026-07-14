#include <iostream>
#include <vector>
#include <string>
#include <iomanip>
#include <fstream>
#include <algorithm>
#include <limits>

using namespace std;

class Student
{
private:
    int studentID;
    string studentName;
    string courseName;
    float marks;
    char grade;

public:
    // Default Constructor
    Student()
    {
        studentID = 0;
        studentName = "";
        courseName = "";
        marks = 0;
        grade = 'F';
    }

    // Parameterized Constructor
    Student(int id, string name, string course, float m)
    {
        studentID = id;
        studentName = name;
        courseName = course;
        marks = m;
        calculateGrade();
    }

    // Getters
    int getStudentID() const
    {
        return studentID;
    }

    string getStudentName() const
    {
        return studentName;
    }

    string getCourseName() const
    {
        return courseName;
    }

    float getMarks() const
    {
        return marks;
    }

    char getGrade() const
    {
        return grade;
    }

    // Setters
    void setStudentName(string name)
    {
        studentName = name;
    }

    void setCourseName(string course)
    {
        courseName = course;
    }

    void setMarks(float m)
    {
        marks = m;
        calculateGrade();
    }

    // Grade Calculation
    void calculateGrade()
    {
        if (marks >= 90)
            grade = 'A';
        else if (marks >= 80)
            grade = 'B';
        else if (marks >= 70)
            grade = 'C';
        else if (marks >= 60)
            grade = 'D';
        else
            grade = 'F';
    }

    // Save Student Record
    void saveToFile(ofstream &file) const
    {
        file << studentID << endl;
        file << studentName << endl;
        file << courseName << endl;
        file << marks << endl;
    }

    // Load Student Record
    void loadFromFile(ifstream &file)
    {
        file >> studentID;
        file.ignore();

        getline(file, studentName);
        getline(file, courseName);

        file >> marks;
        file.ignore();

        calculateGrade();
    }
};

void saveToFile(const vector<Student> &students);
void loadFromFile(vector<Student> &students);

void addStudent(vector<Student> &students);
void viewStudents(const vector<Student> &students);
void searchStudent(const vector<Student> &students);
void updateStudent(vector<Student> &students);
void deleteStudent(vector<Student> &students);

int main()
{

    vector<Student> students;
    loadFromFile(students);

    int choice;

    do
    {
        cout << "\n=========================================\n";
        cout << "   STUDENT MANAGEMENT SYSTEM\n";
        cout << "=========================================\n";
        cout << "1. Add Student\n";
        cout << "2. View Students\n";
        cout << "3. Search Student\n";
        cout << "4. Update Student\n";
        cout << "5. Delete Student\n";
        cout << "6. Exit\n";
        cout << "Enter your choice: ";
        if (!(cin >> choice))
        {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Invalid Input! Please enter a number.\n";
            continue;
        }

        try
        {
            switch (choice)
            {
            case 1:
                addStudent(students);
                break;

            case 2:
                viewStudents(students);
                break;

            case 3:
                searchStudent(students);
                break;

            case 4:
                updateStudent(students);
                break;

            case 5:
                deleteStudent(students);
                break;

            case 6:
                saveToFile(students);
                cout << "\nData Saved Successfully.\n";
                cout << "Thank you for using Student Management System.\n";
                break;

            default:
                cout << "\nInvalid Choice! Please try again.\n";
            }
        }
        catch (const exception &e)
        {
            cout << "\nError: " << e.what() << endl;
        }
        catch (...)
        {
            cout << "\nUnknown Error!\n";
        }

    } while (choice != 6);

    return 0;
}

void saveToFile(const vector<Student> &students)
{
    ofstream file("students.txt");

    if (!file)
    {
        cout << "Error creating file.\n";
        return;
    }

    file << students.size() << endl;

    for (const auto &student : students)
    {
        student.saveToFile(file);
    }

    file.close();
}

void loadFromFile(vector<Student> &students)
{
    ifstream file("students.txt");

    if (!file)
        return;

    int total;

    file >> total;
    file.ignore();

    students.clear();

    for (int i = 0; i < total; i++)
    {
        Student s;
        s.loadFromFile(file);
        students.push_back(s);
    }

    file.close();
}

void addStudent(vector<Student> &students)
{
    int id;
    string name, course;
    float marks;

    cout << "\nEnter Student ID: ";

    while (!(cin >> id))
    {
        cout << "Invalid ID! Enter numeric value: ";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }

    for (const auto &student : students)
    {
        if (student.getStudentID() == id)
        {
            cout << "\nStudent ID already exists!\n";
            return;
        }
    }

    cin.ignore();

    cout << "Enter Student Name: ";
    getline(cin, name);

    cout << "Enter Course Name: ";
    getline(cin, course);

    while (true)
    {
        cout << "Enter Marks (0-100): ";

        if (!(cin >> marks))
        {
            cout << "Invalid Input!\n";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            continue;
        }

        if (marks < 0 || marks > 100)
        {
            cout << "Marks should be between 0 and 100.\n";
            continue;
        }

        break;
    }

    students.push_back(Student(id, name, course, marks));

    cout << "\nStudent Added Successfully.\n";
}

void viewStudents(const vector<Student> &students)
{
    if (students.empty())
    {
        cout << "\nNo Student Records Found.\n";
        return;
    }

    cout << "\n-------------------------------------------------------------------------------------------\n";
    cout << left << setw(10) << "ID"
         << setw(25) << "Name"
         << setw(25) << "Course"
         << setw(10) << "Marks"
         << setw(10) << "Grade" << endl;

    cout << "-------------------------------------------------------------------------------------------\n";

    for (const auto &student : students)
    {
        cout << left << setw(10) << student.getStudentID()
             << setw(25) << student.getStudentName()
             << setw(25) << student.getCourseName()
             << setw(10) << student.getMarks()
             << setw(10) << student.getGrade()
             << endl;
    }
}

void searchStudent(const vector<Student> &students)
{
    if (students.empty())
    {
        cout << "\nNo Records Available.\n";
        return;
    }

    int choice;

    cout << "\nSearch Student By";
    cout << "\n1. Student ID";
    cout << "\n2. Student Name";
    cout << "\nEnter Choice: ";
    cin >> choice;

    cin.ignore();

    if (choice == 1)
    {
        int id;

        cout << "Enter Student ID: ";
        cin >> id;

        for (const auto &student : students)
        {
            if (student.getStudentID() == id)
            {
                cout << "\nStudent Found\n";

                cout << "ID      : " << student.getStudentID() << endl;
                cout << "Name    : " << student.getStudentName() << endl;
                cout << "Course  : " << student.getCourseName() << endl;
                cout << "Marks   : " << student.getMarks() << endl;
                cout << "Grade   : " << student.getGrade() << endl;

                return;
            }
        }

        cout << "\nStudent Not Found.\n";
    }
    else if (choice == 2)
    {
        string name;

        cout << "Enter Student Name: ";
        getline(cin, name);

        bool found = false;

        for (const auto &student : students)
        {
            if (student.getStudentName() == name)
            {
                cout << "\nStudent Found\n";

                cout << "ID      : " << student.getStudentID() << endl;
                cout << "Name    : " << student.getStudentName() << endl;
                cout << "Course  : " << student.getCourseName() << endl;
                cout << "Marks   : " << student.getMarks() << endl;
                cout << "Grade   : " << student.getGrade() << endl;

                found = true;
            }
        }

        if (!found)
            cout << "\nStudent Not Found.\n";
    }
    else
    {
        cout << "\nInvalid Choice.\n";
    }
}

void updateStudent(vector<Student> &students)
{
    int id;

    cout << "\nEnter Student ID to Update: ";
    cin >> id;

    cin.ignore();

    for (auto &student : students)
    {
        if (student.getStudentID() == id)
        {
            string name;
            string course;
            float marks;

            cout << "Enter New Name: ";
            getline(cin, name);

            cout << "Enter New Course: ";
            getline(cin, course);

            while (true)
            {
                cout << "Enter New Marks: ";

                if (!(cin >> marks))
                {
                    cout << "Invalid Input!\n";
                    cin.clear();
                    cin.ignore(numeric_limits<streamsize>::max(), '\n');
                    continue;
                }

                if (marks < 0 || marks > 100)
                {
                    cout << "Marks must be between 0 and 100.\n";
                    continue;
                }

                break;
            }

            student.setStudentName(name);
            student.setCourseName(course);
            student.setMarks(marks);

            cout << "\nStudent Updated Successfully.\n";

            return;
        }
    }

    cout << "\nStudent ID Not Found.\n";
}

void deleteStudent(vector<Student> &students)
{
    int id;

    cout << "\nEnter Student ID to Delete: ";
    cin >> id;

    for (auto it = students.begin(); it != students.end(); it++)
    {
        if (it->getStudentID() == id)
        {
            char choice;

            cout << "Are you sure? (Y/N): ";
            cin >> choice;

            if (choice == 'Y' || choice == 'y')
            {
                students.erase(it);

                cout << "\nStudent Deleted Successfully.\n";
            }
            else
            {
                cout << "\nDelete Cancelled.\n";
            }

            return;
        }
    }

    cout << "\nStudent ID Not Found.\n";
}
