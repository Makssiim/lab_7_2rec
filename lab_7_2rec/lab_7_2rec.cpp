// Lab_7_2_2.cpp
// Рекурсивне опрацювання багатовимірних масивів
// Варіант 23

#include <iostream>
#include <iomanip>
#include <time.h>

using namespace std;

// ----- Рекурсивне створення матриці -----
void CreateRow(int** a, int n, int Low, int High, int row, int col)
{
    a[row][col] = Low + rand() % (High - Low + 1);

    if (col < n - 1)
        CreateRow(a, n, Low, High, row, col + 1);
}

void CreateRows(int** a, int n, int Low, int High, int row)
{
    CreateRow(a, n, Low, High, row, 0);

    if (row < n - 1)
        CreateRows(a, n, Low, High, row + 1);
}

// ----- Рекурсивний вивід -----
void PrintRow(int** a, int n, int row, int col)
{
    cout << setw(4) << a[row][col];

    if (col < n - 1)
        PrintRow(a, n, row, col + 1);
    else
        cout << endl;
}

void PrintRows(int** a, int n, int row)
{
    PrintRow(a, n, row, 0);

    if (row < n - 1)
        PrintRows(a, n, row + 1);
    else
        cout << endl;
}

// ----- Рекурсивний пошук мінімального НАД побічною діагоналлю -----
void FindMinAbove(int** a, int n, int i, int j,
    int& min, int& min_i, int& min_j)
{
    if (j < n - 1 - i)
    {
        if (a[i][j] < min)
        {
            min = a[i][j];
            min_i = i;
            min_j = j;
        }
    }

    if (j < n - 1)
        FindMinAbove(a, n, i, j + 1, min, min_i, min_j);
    else if (i < n - 1)
        FindMinAbove(a, n, i + 1, 0, min, min_i, min_j);
}

// ----- Рекурсивний пошук максимального ПІД побічною діагоналлю -----
void FindMaxBelow(int** a, int n, int i, int j,
    int& max, int& max_i, int& max_j)
{
    if (j > n - 1 - i)
    {
        if (a[i][j] > max)
        {
            max = a[i][j];
            max_i = i;
            max_j = j;
        }
    }

    if (j < n - 1)
        FindMaxBelow(a, n, i, j + 1, max, max_i, max_j);
    else if (i < n - 1)
        FindMaxBelow(a, n, i + 1, 0, max, max_i, max_j);
}

// ----- Функція обміну -----
void Swap(int& a, int& b)
{
    int temp = a;
    a = b;
    b = temp;
}

// ----- Основна рекурсивна обробка -----
void ProcessRecursive(int** a, int n, int& sum)
{
    int min = INT_MAX;
    int max = INT_MIN;

    int min_i = -1, min_j = -1;
    int max_i = -1, max_j = -1;

    FindMinAbove(a, n, 0, 0, min, min_i, min_j);
    FindMaxBelow(a, n, 0, 0, max, max_i, max_j);

    if (min_i != -1 && max_i != -1)
    {
        Swap(a[min_i][min_j], a[max_i][max_j]);
        sum = min + max;
    }
    else
    {
        sum = 0;
        cout << "Required elements not found" << endl;
    }
}

// ----- main -----
int main()
{
    srand((unsigned)time(NULL));

    int n;
    cout << "Enter n = ";
    cin >> n;

    int Low = 1, High = 50;

    int** a = new int* [n];
    for (int i = 0; i < n; i++)
        a[i] = new int[n];

    CreateRows(a, n, Low, High, 0);

    cout << "\nInitial matrix:\n";
    PrintRows(a, n, 0);

    int sum = 0;

    ProcessRecursive(a, n, sum);

    cout << "Sum of swapped elements = " << sum << endl;

    cout << "\nModified matrix:\n";
    PrintRows(a, n, 0);

    for (int i = 0; i < n; i++)
        delete[] a[i];
    delete[] a;

    return 0;
}