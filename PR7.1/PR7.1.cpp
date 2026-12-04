// Lab_7_1.cpp
// Чебанов Олег
// Лабораторна робота № 7.1
// Пошук заданих елементів та впорядкування рядків / стовпчиків матриці.
// Варіант 16

#include <iostream>
#include <iomanip>
#include <time.h>

using namespace std;

void Create(int** Z, const int rowCount, const int colCount, const int Low,
    const int High);
void Print(int** Z, const int rowCount, const int colCount);
void Sort(int** Z, const int rowCount, const int colCount);
void Change(int** Z, const int row1, const int row2, const int colCount);
void Calc(int** Z, const int rowCount, const int colCount, int& S, int& k);

int main()
{
    srand((unsigned)time(NULL));

    int Low = 11;
    int High = 67;

    int rowCount = 7;
    int colCount = 5;

    int** Z = new int* [rowCount];
    for (int i = 0; i < rowCount; i++)
        Z[i] = new int[colCount];

    Create(Z, rowCount, colCount, Low, High);
    Print(Z, rowCount, colCount);
    Sort(Z, rowCount, colCount);
    Print(Z, rowCount, colCount);

    int S = 0;
    int k = 0;
    Calc(Z, rowCount, colCount, S, k);
    cout << "S = " << S << endl;
    cout << "k = " << k << endl;
    Print(Z, rowCount, colCount);

    for (int i = 0; i < rowCount; i++)
        delete[] Z[i];
    delete[] Z;

    return 0;
}

void Create(int** Z, const int rowCount, const int colCount, const int Low,
    const int High)
{
    for (int i = 0; i < rowCount; i++)
        for (int j = 0; j < colCount; j++)
            Z[i][j] = Low + rand() % (High - Low + 1);
}

void Print(int** Z, const int rowCount, const int colCount)
{
    cout << endl;
    for (int i = 0; i < rowCount; i++)
    {
        for (int j = 0; j < colCount; j++)
            cout << setw(4) << Z[i][j];
        cout << endl;
    }
    cout << endl;
}

void Sort(int** Z, const int rowCount, const int colCount)
{
    for (int i0 = 0; i0 < rowCount - 1; i0++)
        for (int i1 = 0; i1 < rowCount - i0 - 1; i1++)
            if ((Z[i1][0] < Z[i1 + 1][0])
                ||
                (Z[i1][0] == Z[i1 + 1][0] &&
                    Z[i1][1] < Z[i1 + 1][1])
                ||
                (Z[i1][0] == Z[i1 + 1][0] &&
                    Z[i1][1] == Z[i1 + 1][1] &&
                    Z[i1][2] < Z[i1 + 1][2]))
                Change(Z, i1, i1 + 1, colCount);
}

void Change(int** Z, const int row1, const int row2, const int colCount)
{
    int tmp;
    for (int j = 0; j < colCount; j++)
    {
        tmp = Z[row1][j];
        Z[row1][j] = Z[row2][j];
        Z[row2][j] = tmp;
    }
}

void Calc(int** Z, const int rowCount, const int colCount, int& S, int& k)
{
    S = 0;
    k = 0;
    for (int i = 0; i < rowCount; i++)
        for (int j = 0; j < colCount; j++)
            if (!(Z[i][j] % 2 == 0 && Z[i][j] % 13 == 0))
            {
                S += Z[i][j];
                k++;
                Z[i][j] = 0;
            }
}