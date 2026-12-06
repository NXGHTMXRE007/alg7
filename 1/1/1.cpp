#include <iostream>
#include <vector>
#include <algorithm>
#include <iomanip>

using namespace std;

long long factorial(int n) {
    if (n <= 1) return 1;
    return n * factorial(n - 1);
}

int tribonacci(int n) {
    if (n == 0 || n == 1) return 0;
    if (n == 2) return 1;
    return tribonacci(n - 1) + tribonacci(n - 2) + tribonacci(n - 3);
}

const int MAZE_SIZE = 4;
char maze[MAZE_SIZE][MAZE_SIZE] = {
    {'S', '.', '#', '.'},
    {'.', '.', '#', '.'},
    {'#', '.', '.', '.'},
    {'.', '#', '.', 'F'}
};
bool visited[MAZE_SIZE][MAZE_SIZE] = { false };

bool findPath(int x, int y) {
    if (x < 0 || x >= MAZE_SIZE || y < 0 || y >= MAZE_SIZE) return false;
    if (maze[x][y] == '#' || visited[x][y]) return false;
    if (maze[x][y] == 'F') return true;

    visited[x][y] = true;
    if (maze[x][y] != 'S') maze[x][y] = '*';

    if (findPath(x + 1, y) || findPath(x - 1, y) || findPath(x, y + 1) || findPath(x, y - 1)) {
        return true;
    }

    if (maze[x][y] != 'S') maze[x][y] = '.';
    return false;
}

void bubbleSort(int arr[], int n) {
    for (int i = 0; i < n - 1; ++i) {
        bool swapped = false;
        for (int j = 0; j < n - i - 1; ++j) {
            if (arr[j] > arr[j + 1]) {
                swap(arr[j], arr[j + 1]);
                swapped = true;
            }
        }
        if (!swapped) break;
    }
}


void insertionSort(int arr[], int n) {
    for (int i = 1; i < n; ++i) {
        int key = arr[i];
        int j = i - 1;
        while (j >= 0 && arr[j] > key) {
            arr[j + 1] = arr[j];
            j--;
        }
        arr[j + 1] = key;
    }
}


void selectionSort(int arr[], int n) {
    for (int i = 0; i < n - 1; ++i) {
        int minIndex = i;
        for (int j = i + 1; j < n; ++j) {
            if (arr[j] < arr[minIndex]) minIndex = j;
        }
        if (minIndex != i) swap(arr[i], arr[minIndex]);
    }
}

void printArray(const int arr[], int n) {
    for (int i = 0; i < n; ++i) cout << arr[i] << " ";
    cout << endl;
}



int main() {
    setlocale(LC_ALL, "ru");

    cout << "Факториал 5! = " << factorial(5) << endl;

    cout << "7-е число Трибоначчи: " << tribonacci(7) << endl;

    cout << "Обход лабиринта" << endl;
    if (findPath(0, 0)) {
        cout << "Путь найден:" << endl;
        for (int i = 0; i < MAZE_SIZE; ++i) {
            for (int j = 0; j < MAZE_SIZE; ++j) cout << maze[i][j] << " ";
            cout << endl;
        }
    }
    else {
        cout << "Путь не найден." << endl;
    }


    const int n = 7;
    int arr[n] = { 64, 25, 12, 22, 11, 90, 25 };
    int arr2[n] = { 64, 25, 12, 22, 11, 90, 25 };
    int arr3[n] = { 64, 25, 12, 22, 11, 90, 25 };

    cout << "Исходный массив: ";
    printArray(arr, n);
    cout << endl;

    bubbleSort(arr, n);
    cout << "Пузырьковая сортировка: ";
    printArray(arr, n);


    insertionSort(arr2, n);
    cout << "Сортировка вставками:   ";
    printArray(arr2, n);

    selectionSort(arr3, n);
    cout << "Сортировка выбором:     ";
    printArray(arr3, n);
    return 0;
}