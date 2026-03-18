// student data.cpp : This file contains the 'main' function. Program execution begins and ends there.
//

#include <iostream>
#include <fstream>
#include <iomanip>
#include <string>

using namespace std;

// struct for each student
struct Student {
	string lastName;
	int studentID;
	int* scores;
	double avg;
	char grade;
};

// function prototypes
Student* readData(ifstream& file, int& numStudents, int& numTests);
void calcAvg(Student s[], int n, int t);
void assignGrade(Student s[], int n);
void printReport(const Student s[], int n, int t);
void freeMemory(Student s[], int n);

// main
int main() {
	string filename;

	cout << "Enter filename: ";
	cin >> filename;

	ifstream file(filename);

	if (!file) {
		cout << "Could not open file. Make sure it's in the right place.\n";
		return 1;
	}

	int numStudents = 0;
	int numTests = 0;

	Student* students = readData(file, numStudents, numTests);
	file.close();

	calcAvg(students, numStudents, numTests);
	assignGrade(students, numStudents);
	printReport(students, numStudents, numTests);
	freeMemory(students, numStudents);

	return 0;
}

// read file data
Student* readData(ifstream& file, int& numStudents, int& numTests) {
	file >> numStudents >> numTests;

	Student* arr = new Student[numStudents];

	for (int i = 0; i < numStudents; i++) {
		file >> arr[i].lastName >> arr[i].studentID;

		arr[i].scores = new int[numTests];

		for (int j = 0; j < numTests; j++) {
			file >> arr[i].scores[j];
		}

		 arr[i].avg = 0.0;
		 arr[i].grade = 'F';

	}  
	 
	return arr;

}

	// calculate averages
	void calcAvg(Student s[], int n, int t) {
		for (int i = 0; i < n; i++) {
			int total = 0;

			for (int j = 0; j < t; j++) {
				total += s[i].scores[j];

			}

			s[i].avg = (double)total / t;

		}
	}

	// assign letter grades
	void assignGrade(Student s[], int n) {
		for (int i = 0; i < n; i++) {
			if (s[i].avg >= 90) s[i].grade = 'A';
			else if (s[i].avg >= 80) s[i].grade = 'B';
			else if (s[i].avg >= 70) s[i].grade = 'C';
			else if (s[i].avg >= 60) s[i].grade = 'D';
			else s[i].grade = 'F';

		}

	}

	// print nice formatted report
	void printReport(const Student s[], int n, int t) {
		cout << fixed << setprecision(2);

		cout << "\nCOURSE GRADE REPORT\n";
		cout << "-----------------------------------------------\n";

		cout << left << setw(15) << "Last Name"
			<< setw(12) << "Student ID";

		for (int i = 0; i < n; i++) {
			cout << setw(8) << ("Test" + to_string(i + 1));

		}

		cout << setw(10) << "Average"
			<< setw(8) << "Grade" << endl;

		cout << "-----------------------------------------------\n";

		for (int i = 0; i < n; i++) {
			cout << left << setw(15) << s[i].lastName
				<< setw(12) << s[i].studentID;

			for (int j = 0; j < t; j++) {
				cout << setw(8) << s[i].scores[j];

			}

			cout << setw(10) << s[i].avg
				<< setw(8) << s[i].grade << endl;

		}
	}

	// clean up memory
	void freeMemory(Student s[], int n) {
		for (int i = 0; i < n; i++) {
			delete[] s[i].scores;

		}
		delete[] s;

	}


