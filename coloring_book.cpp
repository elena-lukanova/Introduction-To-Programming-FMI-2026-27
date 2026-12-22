#include <iostream>
#include <fstream>
using namespace std;

const int MAX_SIZE = 100;

void colorConnectedArea(int table[MAX_SIZE][MAX_SIZE], int N, int M, int row, int col, int targetDigit, int paintSymbol) {
    if (row < 0 || row > N || col < 0 || col > M) {
        return;
    }

    if (table[row][col] != targetDigit) {
        return;
    }
    else {
        table[row][col] = paintSymbol;

        colorConnectedArea(table, N, M, row - 1, col - 1, targetDigit, paintSymbol);
        colorConnectedArea(table, N, M, row - 1, col, targetDigit, paintSymbol);
        colorConnectedArea(table, N, M, row - 1, col + 1, targetDigit, paintSymbol);
        colorConnectedArea(table, N, M, row, col - 1, targetDigit, paintSymbol);
        colorConnectedArea(table, N, M, row, col + 1, targetDigit, paintSymbol);
        colorConnectedArea(table, N, M, row + 1, col - 1, targetDigit, paintSymbol);
        colorConnectedArea(table, N, M, row + 1, col, targetDigit, paintSymbol);
        colorConnectedArea(table, N, M, row + 1, col + 1, targetDigit, paintSymbol);
    }
}

void printTable(int table[MAX_SIZE][MAX_SIZE], int N, int M) {
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < M; j++) {
            if (table[i][j] >= 0 && table[i][j] <= 9) {
                cout << table[i][j] << " ";
            }
            else {
                cout << (char)table[i][j] << " ";
            }
        }
        cout << endl;
    }
}

int main()
{
    ifstream inFile("template.txt");

    int N;
    int M;
    inFile >> N;
    inFile >> M;

    int table[MAX_SIZE][MAX_SIZE];

    for (int i = 0; i < N; i++) {
        for (int j = 0; j < M; j++) {
            inFile >> table[i][j];
        }
    }

    inFile.close();

    int row;
    int col;
    char paintSymbol;
    cin >> row >> col >> paintSymbol;

    int targetDigit = table[row][col];

    colorConnectedArea(table, N, M, row, col, targetDigit, paintSymbol);

    ofstream outFile("drawing.txt");

    printTable(table, N, M);

    outFile.close();

    return 0;
}