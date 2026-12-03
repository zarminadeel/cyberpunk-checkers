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
    cout<<"  ";
    for (int c=0; c<row; c++) {
        cout<<c+1<<" ";
    }
    cout<<endl;
    for (int r=0; r<row; r++) {
        cout<<char('a'+r)<<"|";
        for (int c=0; c<col; c++) {
            cout<<board[r][c]<<" ";
        }
        cout<<endl;
    }

}

void displayPieceCount(char brd[][8]) {
    int blackCount = 0, whiteCount = 0;
    for (int r=0; r<8; r++) {
        for (int c=0; c<8; c++) {
            if (brd[r][c]=='b' || brd[r][c]=='B') {
                blackCount++;
            }
            if (brd[r][c]=='w' || brd[r][c]=='W') {
                whiteCount++;
            }
        }
    }
    cout<<"Player1 piece count: "<<blackCount<<" Player2 piece count: "<<whiteCount<<endl;
}

bool isDarkSquare(char brd[][8], int x, int y) {
    if (x == 'a' || x == 'c' || x == 'e' || x == 'g') {
        if (y % 2 != 0) {
            return true;
        }
    }
    if (x == 'b' || x == 'd' || x == 'f' || x == 'h') {
        if (y % 2 == 0) {
            return true;
        }
    }
    return false;
}

bool isVaildSquare(char brd[][8], int x, int y) {
    if ((x == 'a' || x == 'b' || x == 'c' || x == 'd' || x == 'e' || x == 'f' || x == 'g' || x == 'h')&&(y == 1 || y == 2 || y == 3 || y == 4 || y == 5 || y == 6 || y == 7 || y == 8)) {
        return true;
    }
    return false;
}

void convertSquare(char brd[][8], int x, int y) {

}

int main() {
    initboard();
    printboard();
    displayPieceCount(board);
    return 0;
}