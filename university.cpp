#include <iostream>
#include <string>
#include <limits>
using namespace std;

struct Course {
        string courseCode;
        Course* next;
};

struct Student {
        int rollNo;
        string name;
        string department;
        Course* courseHead;
        Student* next;
        Student* hashNext;
};

Student* head = nullptr;
const int SIZE = 10;
Student* hashTable[SIZE] = {nullptr};

int hashFunction(int rollNo)
{
        return ((rollNo % SIZE) + SIZE) % SIZE;
}

int readInt(const string& prompt)
{
        int value;
        while (true)
        {
                cout << prompt;
                if (cin >> value)
                {
                        return value;
                }
                cout << "Invalid input! Please enter a valid integer.\n";
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
        }
}

Student* findStudent(int rollNo)
{
        int index = hashFunction(rollNo);
        Student* temp = hashTable[index];
        while (temp != nullptr)
        {
                if (temp->rollNo == rollNo)
                {
                        return temp;
                }
                temp = temp->hashNext;
        }
        return nullptr;
}

void printCourses(const Course* c)
{
        if (c == nullptr)
        {
                cout << "None";
                return;
        }
        while (c != nullptr)
        {
                cout << c->courseCode;
                if (c->next != nullptr)
                {
                        cout << ", ";
                }
                c = c->next;
        }
}

void registerStudent()
{
        int rollNo = readInt("Enter student Roll Number: ");

        if (findStudent(rollNo) != nullptr)
        {
                cout << "Roll Number already exists!\n";
                return;
        }

        Student* s = new Student;
        s->rollNo = rollNo;

        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Enter Student Name: ";
        getline(cin, s->name);

        cout << "Enter Department: ";
        getline(cin, s->department);

        s->courseHead = nullptr;

        s->next = head;
        head = s;

        int index = hashFunction(rollNo);
        s->hashNext = hashTable[index];
        hashTable[index] = s;

        cout << "Student registered successfully!\n";
}

void searchStudent()
{
        int rollNo = readInt("Enter Roll Number to search: ");
        Student* temp = findStudent(rollNo);

        if (temp == nullptr)
        {
                cout << "Student not found!\n";
                return;
        }

        cout << "\nStudent Found!\n";
        cout << "Roll Number: " << temp->rollNo << endl;
        cout << "Name: " << temp->name << endl;
        cout << "Department: " << temp->department << endl;
        cout << "Enrolled Courses: ";
        printCourses(temp->courseHead);
        cout << endl;
}

void updateStudent()
{
        int rollNo = readInt("Enter Roll Number to update: ");
        Student* temp = findStudent(rollNo);

        if (temp == nullptr)
        {
                cout << "Student not found!\n";
                return;
        }

        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Enter New Student Name: ";
        getline(cin, temp->name);

        cout << "Enter New Department: ";
        getline(cin, temp->department);

        cout << "Student details updated successfully!\n";
}

void enrollCourse()
{
        int rollNo = readInt("Enter student Roll Number: ");
        Student* temp = findStudent(rollNo);

        if (temp == nullptr)
        {
                cout << "Student not found!\n";
                return;
        }

        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        string code;
        cout << "Enter Course Code to enroll: ";
        getline(cin, code);

        Course* c = temp->courseHead;
        while (c != nullptr)
        {
                if (c->courseCode == code)
                {
                        cout << "Student is already enrolled in this course!\n";
                        return;
                }
                c = c->next;
        }

        Course* newCourse = new Course;
        newCourse->courseCode = code;
        newCourse->next = temp->courseHead;
        temp->courseHead = newCourse;

        cout << "Course enrolled successfully!\n";
}

void withdrawCourse()
{
        int rollNo = readInt("Enter student Roll Number: ");
        Student* temp = findStudent(rollNo);

        if (temp == nullptr)
        {
                cout << "Student not found!\n";
                return;
        }

        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        string code;
        cout << "Enter Course Code to withdraw: ";
        getline(cin, code);

        Course* curr = temp->courseHead;
        Course* prev = nullptr;

        while (curr != nullptr && curr->courseCode != code)
        {
                prev = curr;
                curr = curr->next;
        }

        if (curr == nullptr)
        {
                cout << "Course not found in student's enrollment list!\n";
                return;
        }

        if (prev == nullptr)
        {
                temp->courseHead = curr->next;
        }
        else
        {
                prev->next = curr->next;
        }

        delete curr;
        cout << "Withdrawn from course successfully!\n";
}

void removeStudent()
{
        int rollNo = readInt("Enter Roll Number to remove: ");
        int index = hashFunction(rollNo);

        Student* currHash = hashTable[index];
        Student* prevHash = nullptr;

        while (currHash != nullptr && currHash->rollNo != rollNo)
        {
                prevHash = currHash;
                currHash = currHash->hashNext;
        }

        if (currHash == nullptr)
        {
                cout << "Student not found!\n";
                return;
        }

        if (prevHash == nullptr)
        {
                hashTable[index] = currHash->hashNext;
        }
        else
        {
                prevHash->hashNext = currHash->hashNext;
        }

        Student* currList = head;
        Student* prevList = nullptr;
        while (currList != nullptr && currList != currHash)
        {
                prevList = currList;
                currList = currList->next;
        }

        if (currList != nullptr)
        {
                if (prevList == nullptr)
                {
                        head = currList->next;
                }
                else
                {
                        prevList->next = currList->next;
                }
        }

        Course* c = currHash->courseHead;
        while (c != nullptr)
        {
                Course* nextCourse = c->next;
                delete c;
                c = nextCourse;
        }

        delete currHash;
        cout << "Student record removed successfully!\n";
}

void displayStudents()
{
        Student* temp = head;

        if (temp == nullptr)
        {
                cout << "No student record is available.\n";
                return;
        }

        cout << "\n--- All Registered Students ---\n";
        while (temp != nullptr)
        {
                cout << "\nRoll Number: " << temp->rollNo << endl;
                cout << "Name: " << temp->name << endl;
                cout << "Department: " << temp->department << endl;
                cout << "Enrolled Courses: ";
                printCourses(temp->courseHead);
                cout << endl;
                temp = temp->next;
        }
}

void cleanupAll()
{
        Student* curr = head;
        while (curr != nullptr)
        {
                Student* nextStudent = curr->next;

                Course* c = curr->courseHead;
                while (c != nullptr)
                {
                        Course* nextCourse = c->next;
                        delete c;
                        c = nextCourse;
                }

                delete curr;
                curr = nextStudent;
        }
        head = nullptr;

        for (int i = 0; i < SIZE; ++i)
        {
                hashTable[i] = nullptr;
        }
}

int main()
{
        int choice;
        do
        {
                cout << "\n--- University Student Registration & Course Enrollment System ---\n";
                cout << "1. Register New Student\n";
                cout << "2. Search Student\n";
                cout << "3. Update Student Information\n";
                cout << "4. Enroll Student in Course\n";
                cout << "5. Withdraw Student from Course\n";
                cout << "6. Remove Student Record\n";
                cout << "7. Display All Students\n";
                cout << "8. Exit\n";
                choice = readInt("Enter your choice: ");

                switch (choice)
                {
                        case 1:
                                registerStudent();
                                break;
                        case 2:
                                searchStudent();
                                break;
                        case 3:
                                updateStudent();
                                break;
                        case 4:
                                enrollCourse();
                                break;
                        case 5:
                                withdrawCourse();
                                break;
                        case 6:
                                removeStudent();
                                break;
                        case 7:
                                displayStudents();
                                break;
                        case 8:
                                cleanupAll();
                                cout << "Exiting the system. Thank you!\n";
                                break;
                        default:
                                cout << "Invalid choice! Please try again.\n";
                }

        } while (choice != 8);

        return 0;
}
