#include <iostream>
using namespace std;
int const row=8;
int const col=8;
char board[row][col];
struct board {
    char player_1[20];
    char player_2[20];
};
void initboard() {
    for (int r=0; r<row; r++) {
        for (int c=0; c<col; c++) {
            board[r][c]=((r+c)%2==1)?'.':' ';
        }
    }
    for (int r=0; r<3; r++) {
        for (int c=0; c<col; c++) {
            if ((r+c)%2==1) {
                board[r][c]='b';
            }
        }
    }
    for (int r=5; r<row; r++) {
        for (int c=0; c<col; c++) {
            if((r+c)%2==1) {
                board[r][c]='w';
            }
        }
    }
}
void printboard() {
    system("cls");
    cout<<" ";
    for (int c=0; c<row; c++) {
        cout<<c<<" ";
    }
    cout<<endl;
    for (int r=0; r<row; r++) {
        cout<<char('a'+r)<<" ";
        for (int c=0; c<col; c++) {
            cout<<board[r][c]<<" ";
        }
        cout<<endl;
    }
}
int cmain() {
    initboard();
    printboard();

    return 0;
    }