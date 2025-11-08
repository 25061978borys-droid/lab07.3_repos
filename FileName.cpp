// Lab_X_Y.cpp
// Муравський Борис
// Лабораторна робота 16
// Опрацювання двовимірних масивів
// Завдання:
// 1. Впорядкувати рядки матриці за зростанням кількості однакових елементів у кожному рядку
// 2. Знайти номер першого стовпця, що не містить жодного від’ємного елемента
// 2025

#include <iostream>
#include <iomanip>
#include <time.h>
using namespace std;

void Create(int** a, const int rowCount, const int colCount, const int Low, const int High);
void Input(int** a, const int rowCount, const int colCount);
void Print(int** a, const int rowCount, const int colCount);

int CountIdentical(const int* row, const int colCount);
void SortRowsByIdenticalCount(int** a, const int rowCount, const int colCount);

int FindFirstNonNegativeCol(int** a, const int rowCount, const int colCount);

int main()
{
    srand((unsigned)time(NULL));

    int Low = -5;
    int High = 5;
    int rowCount, colCount;

    cout << "rowCount = "; cin >> rowCount;
    cout << "colCount = "; cin >> colCount;

    int** a = new int* [rowCount];
    for (int i = 0; i < rowCount; i++)
        a[i] = new int[colCount];

   
    Input(a, rowCount, colCount);

    cout << "\nStart matrix:" << endl;
    Print(a, rowCount, colCount);

   
    SortRowsByIdenticalCount(a, rowCount, colCount);

 
    Print(a, rowCount, colCount);

    
    int colIndex = FindFirstNonNegativeCol(a, rowCount, colCount);
    if (colIndex != -1)
        cout << "2.First column without negative elements having number " << colIndex << endl;
    else
        cout << "2. No columns without negative elements having number" << endl;

    for (int i = 0; i < rowCount; i++)
        delete[] a[i];
    delete[] a;

    return 0;
}


void Create(int** a, const int rowCount, const int colCount, const int Low, const int High)
{
    for (int i = 0; i < rowCount; i++)
        for (int j = 0; j < colCount; j++)
            a[i][j] = Low + rand() % (High - Low + 1);
}


void Input(int** a, const int rowCount, const int colCount)
{
    for (int i = 0; i < rowCount; i++)
    {
        for (int j = 0; j < colCount; j++)
        {
            cout << "a[" << i << "][" << j << "] = ";
            cin >> a[i][j];
        }
        cout << endl;
    }
}


void Print(int** a, const int rowCount, const int colCount)
{
    cout << endl;
    for (int i = 0; i < rowCount; i++)
    {
        for (int j = 0; j < colCount; j++)
            cout << setw(5) << a[i][j];
        cout << endl;
    }
    cout << endl;
}


int CountIdentical(const int* row, const int colCount)
{
    int count = 0;
    for (int i = 0; i < colCount; i++)
        for (int j = i + 1; j < colCount; j++)
            if (row[i] == row[j])
                count++;
    return count;
}


void SortRowsByIdenticalCount(int** a, const int rowCount, const int colCount)
{
    for (int i = 0; i < rowCount - 1; i++)
        for (int j = 0; j < rowCount - i - 1; j++)
        {
            if (CountIdentical(a[j], colCount) > CountIdentical(a[j + 1], colCount))
            {
               
                for (int k = 0; k < colCount; k++)
                    swap(a[j][k], a[j + 1][k]);
            }
        }
}


int FindFirstNonNegativeCol(int** a, const int rowCount, const int colCount)
{
    for (int j = 0; j < colCount; j++)
    {
        bool hasNegative = false;
        for (int i = 0; i < rowCount; i++)
        {
            if (a[i][j] < 0)
            {
                hasNegative = true;
                break;
            }
        }
        if (!hasNegative)
            return j;  
    }
    return -1; 
