#include <iostream>
#include <iomanip>
#include <ctime>
#include <cstdlib>
using namespace std;

const int ROWS = 8;
const int COLS = 5;

void Create(int T[ROWS][COLS], int low, int high, int i = 0, int j = 0);
void Print(int T[ROWS][COLS], int i = 0, int j = 0);
bool CheckCriterion(int T[ROWS][COLS], int i = 0, int j = 0);
void SortRows(int T[ROWS][COLS], int n = ROWS);
void SwapRows(int T[ROWS][COLS], int r1, int r2);

int main() {
    srand((unsigned)time(NULL));

    int T[ROWS][COLS];
    int Low = -17, High = 14;

    Create(T, Low, High);

    cout << "Початкова матриця T (8x5):\n";
    Print(T);

    if (CheckCriterion(T)) {
        cout << "\nКритерій виконано: всі від’ємні, крім кратних 4.\n";
        SortRows(T);
        cout << "\nМатриця після рекурсивного сортування рядків ↑↑↑ :\n";
        Print(T);
    }
    else {
        cout << "\nКритерій НЕ виконано: не всі елементи від’ємні або є не-кратні 4 додатні.\n";
    }

    return 0;
}

// Рекурсивне створення
void Create(int T[ROWS][COLS], int low, int high, int i, int j) {
    if (i == ROWS) return;
    T[i][j] = low + rand() % (high - low + 1);
    if (j + 1 < COLS)
        Create(T, low, high, i, j + 1);
    else
        Create(T, low, high, i + 1, 0);
}

// Рекурсивний вивід
void Print(int T[ROWS][COLS], int i, int j) {
    if (i == ROWS) return;
    cout << setw(5) << T[i][j];
    if (j + 1 < COLS)
        Print(T, i, j + 1);
    else {
        cout << endl;
        Print(T, i + 1, 0);
    }
}

// Рекурсивна перевірка критерію
bool CheckCriterion(int T[ROWS][COLS], int i, int j) {
    if (i == ROWS) return true;
    int x = T[i][j];
    if (x >= 0 && x % 4 != 0) return false;
    if (j + 1 < COLS)
        return CheckCriterion(T, i, j + 1);
    else
        return CheckCriterion(T, i + 1, 0);
}

// Допоміжна функція для обміну рядків
void SwapRows(int T[ROWS][COLS], int r1, int r2) {
    for (int k = 0; k < COLS; k++) {
        int tmp = T[r1][k];
        T[r1][k] = T[r2][k];
        T[r2][k] = tmp;
    }
}

// Рекурсивне сортування (аналог бабл-сорту)
void SortRows(int T[ROWS][COLS], int n) {
    if (n <= 1) return;

    for (int j = 0; j < n - 1; j++) {
        bool swapNeeded = false;
        if (T[j][0] > T[j + 1][0]) swapNeeded = true;
        else if (T[j][0] == T[j + 1][0] && T[j][1] > T[j + 1][1]) swapNeeded = true;
        else if (T[j][0] == T[j + 1][0] && T[j][1] == T[j + 1][1] && T[j][2] > T[j + 1][2])
            swapNeeded = true;

        if (swapNeeded) SwapRows(T, j, j + 1);
    }

    // рекурсивно сортуємо решту
    SortRows(T, n - 1);
}