#include <iostream>
#include <string>
#include <fstream>

using namespace std;

const int course_size = 10;
const int semester_size = 20;

struct Course
{
    string name;
    int creditHours;
    float score = 0;
    string grade;
    double weight;
    double qualityPoints; // calculated: weight × creditHours
    bool isWS_WU;         // if true, exclude from CUM GPA
};

struct Semester
{
    int semesterNumber;
    string semesterType;
    Course courses[10];
    int couresCount;
    float GPA;
};

struct Student
{
    string name;
    int ID;
    Semester semesters[20];
    float cumGPA;
    int semesterCount;
};

void adminMenu();
void studentMenu();
void createStudent(Student &st);
Student loadStudent(int id);
bool studentLogin(Student &st);
void displayTranscript(Student st);
void saveTranscript(Student st);
void enterScores(Student &st, int semesterInndex);
string scoreToGrade(float score);
double scoreToWeight(float score);
double calcSemesterGPA(Semester &s);
double calcCumGPA(Student &st);
double calcQualityPoints(float weight, float creditHours);
void GPA_Calculator();

int main()
{
    cout << "Welcome to GPA Calculator, Enter the mood: \n";
    int choice;
    const int Correct_Password = 12345678;

    while (true)
    {

        cout << "1.Admin" << endl;
        cout << "2.Student" << endl;
        cout << "0.Exit" << endl;
        cin >> choice;

        switch (choice)
        {
        case 1:
            cout << "Enter a Password: \n";
            int enteredPassword;
            cin >> enteredPassword;
            if (enteredPassword == Correct_Password)
                adminMenu();
            else
                cout << "Incorrect Password, pleas try again\n";
            break;
        case 2:
            studentMenu();
            break;
        case 0:
            cout << "Exit" << endl;
            return 0;
        default:
            cout << "You enterd Invaild choice";
            break;
        }
    }
}

void adminMenu()
{
    Student currentStudent;
    int choice;
    do
    {
        cout << "Admin Menu" << endl;
        cout << "1.create new student\n";
        cout << "2.Load student by ID\n";
        cout << "3.Enter scores for a semester\n";
        cout << "4.view student transcript\n";
        cout << "5.Save transcript to file\n";

        cout << "0. back\n";
        cin >> choice;

        switch (choice)
        {
        case 1:
            createStudent(currentStudent);
            break;
        case 2:
            int id;
            cout << "Enter student ID: ";
            cin >> id;
            currentStudent = loadStudent(id);
            break;
        case 3:
            int semIndex;
            cout << "Enter semester index (starting from 0): ";
            cin >> semIndex;
            enterScores(currentStudent, semIndex);
            break;
        case 4:
            displayTranscript(currentStudent);
            break;
        case 5:
            saveTranscript(currentStudent);
            break;

        case 0:
            return;
            break;
        default:
            cout << "Invalid choice" << endl;
            break;
        }
    } while (choice != 0);
}

void studentMenu()
{
    Student currentStudent;

    if (!studentLogin(currentStudent))
        return;

    int choice;
    do
    {
        cout << "Student Menu" << endl;
        cout << "1.View my transcript\n";
        cout << "2.GPA Calculator\n";
        cout << "0.back\n";
        cin >> choice;

        switch (choice)
        {
        case 1:
            displayTranscript(currentStudent);
            break;
        case 2:
            GPA_Calculator();
            break;
        case 0:
            return;
            break;
        default:
            cout << "Invalid choice" << endl;
            break;
        }
    } while (choice != 0);
}

bool studentLogin(Student &st)
{
    int id;
    cout << "Enter your ID: ";
    cin >> id;

    st = loadStudent(id);
    if (st.ID == -1)
    {
        cout << "Student not found!" << endl;
        return false;
    }

    cout << "Welcome, " << st.name << "!" << endl;
    return true;
}

void createStudent(Student &st)
{
    cout << "=== Create new student ===\n";
    cout << "Enter student ID: ";
    cin >> st.ID;
    cin.ignore(); //////
    cout << "Enter student name: ";
    getline(cin, st.name);
    cout << "How many semesters? ";
    cin >> st.semesterCount;

    for (int i = 0; i < st.semesterCount; i++)
    {
        cout << "Semester " << i + 1 << endl;
        st.semesters[i].semesterNumber = i + 1;
        cout << "Type (Fall/spring/Summer): ";
        cin >> st.semesters[i].semesterType;
        cout << "How many courses? ";
        cin >> st.semesters[i].couresCount;

        for (int j = 0; j < st.semesters[i].couresCount; j++)
        {
            cout << "Course " << j + 1 << " name: ";
            cin >> st.semesters[i].courses[j].name;
            cout << "Credtit hours: ";
            cin >> st.semesters[i].courses[j].creditHours;

            st.semesters[i].courses[j].score = 0;
            st.semesters[i].courses[j].grade = "N/A";
            st.semesters[i].courses[j].weight = 0;
            st.semesters[i].courses[j].qualityPoints = 0;
            st.semesters[i].courses[j].isWS_WU = false;
        }

        st.semesters[i].GPA;
    }

    st.cumGPA;

    saveTranscript(st);
    cout << "Student created successfully\n";
    cout << "File saved as: transcript_" << st.ID << ".txt" << endl;
}

Student loadStudent(int id)
{
    Student st;
    string filename = "transcript_" + to_string(id) + ".txt";

    ifstream file(filename);
    if (!file)
    {
        cout << "Student not found!" << endl;
        st.ID = -1;
        return st;
    }

    // load data into struct
    file >> st.ID;
    file.ignore(); // clears the leftover newline after ID
    getline(file, st.name);
    file >> st.semesterCount;

    for (int i = 0; i < st.semesterCount; i++)
    {
        file >> st.semesters[i].semesterNumber;
        file >> st.semesters[i].semesterType;
        file >> st.semesters[i].couresCount;

        for (int j = 0; j < st.semesters[i].couresCount; j++)
        {
            file >> st.semesters[i].courses[j].name;
            file >> st.semesters[i].courses[j].creditHours;
            file >> st.semesters[i].courses[j].score;
            file >> st.semesters[i].courses[j].grade;
            file >> st.semesters[i].courses[j].weight;
            file >> st.semesters[i].courses[j].qualityPoints;
            file >> st.semesters[i].courses[j].isWS_WU;
        }
        file >> st.semesters[i].GPA;
    }

    file >> st.cumGPA;

    file.close();

    cout << "Student loaded successfully" << endl;
    return st;
}

void enterScores(Student &st, int semesterInndex)
{
    Semester &sem = st.semesters[semesterInndex];

    for (int i = 0; i < sem.couresCount; i++)
    {
        cout << "Enter score for " << sem.courses[i].name << ": ";
        cin >> sem.courses[i].score;
        sem.courses[i].grade = scoreToGrade(sem.courses[i].score);
        sem.courses[i].weight = scoreToWeight(sem.courses[i].score);
        sem.courses[i].qualityPoints = calcQualityPoints(sem.courses[i].weight, sem.courses[i].creditHours);
    }

    sem.GPA = calcSemesterGPA(sem);
    st.cumGPA = calcCumGPA(st);
    cout << "Scores entered successfully!" << endl;
}

void displayTranscript(Student st)
{
    cout << "====Transcript====" << endl;
    cout << "Name: " << st.name << endl;
    cout << "ID: " << st.ID << endl;

    for (int i = 0; i < st.semesterCount; i++)
    {
        Semester s = st.semesters[i];
        cout << "Semester " << s.semesterNumber << " (" << s.semesterType << " )" << endl;
        for (int j = 0; j < s.couresCount; j++)
        {
            Course c = s.courses[j];
            cout << c.name << " Score: " << c.score
                 << " Grade: " << c.grade
                 << " Weight: " << c.weight
                 << " QP: " << c.qualityPoints << endl;
        }
        cout << "Semester GPA: " << s.GPA << endl;
    }

    cout << "\nCumulative GPA: " << st.cumGPA << endl;
}

void saveTranscript(Student st)
{
    string filename = "transcript_" + to_string(st.ID) + ".txt";
    ofstream file(filename);

    if (!file)
    {
        cout << "Error saving file!" << endl;
        return;
    }

    file << st.ID << endl;
    file << st.name << endl;
    file << st.semesterCount << endl;

    for (int i = 0; i < st.semesterCount; i++)
    {
        Semester s = st.semesters[i];
        file << s.semesterNumber << endl;
        file << s.semesterType << endl;
        file << s.couresCount << endl;

        for (int j = 0; j < s.couresCount; j++)
        {
            Course c = s.courses[j];
            file << c.name << " " << c.creditHours << " " << c.score << " " << c.grade << " " << c.weight
                 << " " << c.qualityPoints << " " << c.isWS_WU << endl;
        }

        file << s.GPA << endl;
    }

    file << st.cumGPA << endl;
    file.close();
    cout << "Transcript saved!\n";
}

string scoreToGrade(float score)
{
    if (score < 50)
        return "F";
    else if (score >= 50 && score < 52.5)
        return "D";
    else if (score >= 52.5 && score < 55)
        return "D+";
    else if (score >= 55 && score < 60)
        return "C-";
    else if (score >= 60 && score < 65)
        return "C";
    else if (score >= 65 && score < 70)
        return "C+";
    else if (score >= 70 && score < 75)
        return "B-";
    else if (score >= 75 && score < 80)
        return "B";
    else if (score >= 80 && score < 85)
        return "B+";
    else if (score >= 85 && score < 90)
        return "A-";
    else
    {
        return "A";
    }
}

double scoreToWeight(float score)
{

    if (score < 50)
        return 0.00;
    else if (score >= 50 && score < 52.5)
        return 1.00;
    else if (score >= 52.5 && score < 55)
        return 1.30;
    else if (score >= 55 && score < 60)
        return 1.70;
    else if (score >= 60 && score < 65)
        return 2.00;
    else if (score >= 65 && score < 70)
        return 2.30;
    else if (score >= 70 && score < 75)
        return 2.70;
    else if (score >= 75 && score < 80)
        return 3.00;
    else if (score >= 80 && score < 85)
        return 3.30;
    else if (score >= 85 && score < 90)
        return 3.70;
    else
    {
        return 4.00;
    }
}

double calcQualityPoints(float weight, float creditHours)
{

    return weight * creditHours;
}

double calcSemesterGPA(Semester &s)
{
    float totalQP = 0, totalCredits = 0;

    for (int i = 0; i < s.couresCount; i++)
    {
        totalQP += s.courses[i].qualityPoints;
        totalCredits += s.courses[i].creditHours;
    }

    if (totalCredits == 0)
        return 0;
    return totalQP / totalCredits;
}

void GPA_Calculator()
{
    int numCourses;
    cout << "How many courses? ";
    cin >> numCourses;
    float totalQP = 0, totalCredits = 0;

    for (int i = 0; i < numCourses; i++)
    {
        float score, credits;

        cout << "Course " << i + 1 << ":\n";
        cout << "Enter score: ";
        cin >> score;
        cout << "Enter credit hours: ";
        cin >> credits;
        double weight = scoreToWeight(score);
        string grade = scoreToGrade(score);
        double QP = calcQualityPoints(weight, credits);

        cout << "Grade: " << grade << endl;
        cout << "Weight: " << weight << endl;
        cout << "QualityPoints: " << QP << endl;

        totalQP += QP;
        totalCredits += credits;
        if (totalCredits == 0)
        {
            cout << "No credits entered!\n";
            return;
        }
    }

    cout << "Your GPA is: " << totalQP / totalCredits << endl;
    cout << "This is not saved to your transcript";
}

double calcCumGPA(Student &st)
{
    float totalQP_S = 0, totalCredits_S = 0;

    for (int i = 0; i < st.semesterCount; i++)
    {
        for (int j = 0; j < st.semesters[i].couresCount; j++)
        {
            if (!st.semesters[i].courses[j].isWS_WU)
            {
                totalQP_S += st.semesters[i].courses[j].qualityPoints;
                totalCredits_S += st.semesters[i].courses[j].creditHours;
            }
        }
    }

    if (totalCredits_S == 0)
        return 0;
    return totalQP_S / totalCredits_S;
}