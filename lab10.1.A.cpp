#include <iostream>
#include <iomanip>
#include <string>

using namespace std;

enum Spec { ME, MF, FI, IN, KN };

struct Student
{
    string prizv;
    int kurs;
    Spec spec;
    int physic;
    int math;
    int it;
};

void CreateStudents(Student* s, int n);
void PrintStudents(const Student* s, int n);
int FindMinAvgIndex(const Student* s, int n);
void CountSatisfactory(const Student* s, int n, int& physic, int& math, int& it);


int main()
{
    int n;
    cout << "Enter the number of students: ";
    cin >> n;

    Student* s = new Student[n];

    CreateStudents(s, n);

    PrintStudents(s, n);

    int k = FindMinAvgIndex(s, n);
    cout << "\nStudent with the lowest average grade: " << s[k].prizv << endl;

    int physic3, math3, it3;
    CountSatisfactory(s, n, physic3, math3, it3);

    cout << "\nNumber of 'satisfactory' (3) grades\n";
    cout << "Physic: " << physic3 << endl;
    cout << "Math: " << math3 << endl;
    cout << "IT: " << it3 << endl;

    delete[] s;
    return 0;
}

void CreateStudents(Student* s, int n)
{
    for (int i = 0; i < n; i++)
    {
        cout << "\nStudent№" << i + 1 << endl;

        cout << "Surname: ";
        cin >> s[i].prizv;

        cout << "Course (1-6): ";
        cin >> s[i].kurs;

        cout << "Major (0-ME, 1-MF, 2-FI, 3-IN, 4-KN): ";
        int t;
        cin >> t;
        s[i].spec = (Spec)t;

        cout << "Grade in Physics: ";
        cin >> s[i].physic;

        cout << "Grade in Math: ";
        cin >> s[i].math;

        cout << "Grade in IT: ";
        cin >> s[i].it;
    }
}

void PrintStudents(const Student* s, int n)
{
    cout << "\n==========================================================================\n";
    cout << "№  " << setw(12) << "Surname"
        << setw(6) << "Course"
        << setw(12) << "Major"
        << setw(8) << "Physic"
        << setw(8) << "Math"
        << setw(8) << "IT" << endl;
    cout << "==========================================================================\n";

    for (int i = 0; i < n; i++)
    {
        cout << setw(2) << i + 1 << " "
            << setw(12) << s[i].prizv
            << setw(6) << s[i].kurs
            << setw(12) << s[i].spec
            << setw(8) << s[i].physic
            << setw(8) << s[i].math
            << setw(8) << s[i].it << endl;
    }
}

int FindMinAvgIndex(const Student* s, int n)
{
    int index = 0;
    double minAvg = (s[0].physic + s[0].math + s[0].it) / 3.0;

    for (int i = 1; i < n; i++)
    {
        double avg = (s[i].physic + s[i].math + s[i].it) / 3.0;
        if (avg < minAvg)
        {
            minAvg = avg;
            index = i;
        }
    }
    return index;
}

void CountSatisfactory(const Student* s, int n, int& physic, int& math, int& it)
{
    physic = math = it = 0;

    for (int i = 0; i < n; i++)
    {
        if (s[i].physic == 3) physic++;
        if (s[i].math == 3) math++;
        if (s[i].it == 3) it++;
    }
}