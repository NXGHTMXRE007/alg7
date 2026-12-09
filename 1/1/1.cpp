#include <iostream>
#include <string>
#include <vector>
#include <algorithm>

using namespace std;

struct Student {
    string name;
    double avgGrade;
};

void heapifyStudents(vector<Student>& arr, int n, int i) {
    int largest = i;
    int left = 2 * i + 1;
    int right = 2 * i + 2;

    if (left < n && arr[left].avgGrade > arr[largest].avgGrade) largest = left;
    if (right < n && arr[right].avgGrade > arr[largest].avgGrade) largest = right;

    if (largest != i) {
        swap(arr[i], arr[largest]);
        heapifyStudents(arr, n, largest);
    }
}

void heapSortStudents(vector<Student>& arr) {
    int n = static_cast<int>(arr.size());
    for (int i = n / 2 - 1; i >= 0; --i) {
        heapifyStudents(arr, n, i);
    }
    for (int i = n - 1; i > 0; --i) {
        swap(arr[0], arr[i]);
        heapifyStudents(arr, i, 0);
    }
}

void printArray(const int arr[], int n) {
    for (int i = 0; i < n; ++i) cout << arr[i] << " ";
    cout << endl;
}

int main() {
    setlocale(LC_ALL, "ru");

    vector<Student> students = {
        {"Студент1", 4.6},
        {"Студент2", 3.9},
        {"Студент3", 4.9},
        {"Студент4", 4.2}
    };

    heapSortStudents(students);

    cout << "Студенты по возрастанию среднего балла:\n";
    for (const auto& s : students) {
        cout << s.name << " — " << s.avgGrade << endl;
    }

    return 0;
}