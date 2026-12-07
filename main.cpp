//checkers board game
#include <iostream>
using namespace std;
int const row=8;
int const col=8;
char board[row][col];

char player = 'b'; // player1 plays sthe first move and will be assigned black turns.

struct Move {
    int fromRow;
    int fromCol;
    int toRow;
    int toCol;
};


void initboard();
void printboard();
void displayPieceCount(char brd[][8]);
bool isDarkSquare(char x, int y);
bool isValidSquare(char x, int y);
void convertSquare(char x, int y, int &indexX, int &indexY);
bool isOwnPiece(char x, int y, char currentPlayer);
int findCaptures(char currentPlayer, Move captures[]);
void displayCaptures(Move captures[], int count);
bool movePiece(int fromRow, int fromCol, int toRow, int toCol, char currentPlayer);
bool isMandatoryCapture(Move captures[], int count, int fromRow, int fromCol, int toRow, int toCol);
int countPieces(char currentPlayer);
bool isGameOver(char &winner);


int turn = 1; // first turn for player1 has black moves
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

bool isDarkSquare(char x, int y) {
    // if (x == 'a' || x == 'c' || x == 'e' || x == 'g') {
    //     if (y % 2 != 0) {
    //         return false;
    //     }
    // }
    // if (x == 'b' || x == 'd' || x == 'f' || x == 'h') {
    //     if (y % 2 == 0) {
    //         return false;
    //     }
    // }
    // return true;
    int indexX = x - 'a';
    int indexY = y - 1;

    if ((indexX + indexY) % 2 == 1) {
        return true;
    }

    return false;
}

bool isValidSquare(char x, int y) {
    if (x >= 'a' && x <= 'h' && y >= 1 && y <= 8) {
        return true;
    }
    return false;
}

void convertSquare(char x, int y, int &indexX, int &indexY) {
    indexY = y - 1;
    if (x == 'a') {
        indexX = 0;
    }
    if (x == 'b') {
        indexX = 1;
    }
    if (x == 'c') {
        indexX = 2;
    }
    if (x == 'd') {
        indexX = 3;
    }
    if (x == 'e') {
        indexX = 4;
    }
    if (x == 'f') {
        indexX = 5;
    }
    if (x == 'g') {
        indexX = 6;
    }
    if (x == 'h') {
        indexX = 7;
    }
}

bool isOwnPiece(char x, int y, char currentPlayer) {
    int indexX; int indexY;
    convertSquare(x,y,indexX,indexY);
    if (currentPlayer == board[indexX][indexY]) {
        return true;
    }
    return false;
}

int findCaptures(char currentPlayer, Move captures[]) {
    int direction = 0;
    int oppX, oppY, destinationX, destinationY;
    int count = 0;
    char opponent;

    if (currentPlayer == 'b')
    {
        direction = 1;
        opponent = 'w';
    }
    else
    {
        direction = -1;
        opponent = 'b';
    }

    for (int i = 0; i < 8; i++)
    {
        for (int j = 0; j < 8; j++)
        {

            if (board[i][j] == currentPlayer)
            {
                // check left
                oppX = i - 1;
                oppY = j + direction;

                destinationX = i - 2;
                destinationY = j + direction * 2;

                if (oppX >= 0 && oppX < 8 && oppY >= 0 && oppY < 8 && destinationX >= 0 && destinationX < 8 && destinationY >= 0 && destinationY < 8)
                {
                    if (board[oppX][oppY] == opponent && board[destinationX][destinationY] == '.')
                    {
                        captures[count].fromCol = j;
                        captures[count].fromRow = i;
                        captures[count].toCol = destinationY;
                        captures[count].toRow = destinationX;

                        count++;
                    }
                }

                // check right
                oppX = i + 1;
                oppY = j + direction;

                destinationX = i + 2;
                destinationY = j + direction * 2;

                if (oppX >= 0 && oppX < 8 && oppY >= 0 && oppY < 8 && destinationX >= 0 && destinationX < 8 && destinationY >= 0 && destinationY < 8)
                {
                    if (board[oppX][oppY] == opponent && board[destinationX][destinationY] == '.')
                    {
                        captures[count].fromCol = j;
                        captures[count].fromRow = i;
                        captures[count].toCol = destinationY;
                        captures[count].toRow = destinationX;

                        count++;
                    }
                }
            }
        }
    }

    return count;
}

void displayCaptures(Move captures[], int count) {
    char piecex; int piecey;
    int positionX, positionY;
    char destinationx; int destinationy;
    cout<<count<<" capture moves found"<<endl;
    for (int i = 0; i < count; i++) {
        positionX = captures[i].fromRow ;
        positionY = captures[i].fromCol;
        if (positionX == 0) {
            piecex = 'a';
        }
        if (positionX == 1) {
            piecex = 'b';
        }
        if (positionX == 2) {
            piecex = 'c';
        }
        if (positionX == 3) {
            piecex = 'd';
        }
        if (positionX == 4) {
            piecex = 'e';
        }
        if (positionX == 5) {
            piecex = 'f';
        }
        if (positionX == 6) {
            piecex = 'g';
        }
        if (positionX == 7) {
            piecex = 'h';
        }
        piecey = positionY + 1;
        cout <<"piece: "<<piecex<<piecey<<endl;
        positionX = captures[i].toRow ;
        positionY = captures[i].toCol;
        destinationy = positionY + 1;
        if (positionX == 0) {
            destinationx = 'a';
        }
        if (positionX == 1) {
            destinationx = 'b';
        }
        if (positionX == 2) {
            destinationx = 'c';
        }
        if (positionX == 3) {
            destinationx = 'd';
        }
        if (positionX == 4) {
            destinationx = 'e';
        }
        if (positionX == 5) {
            destinationx = 'f';
        }
        if (positionX == 6) {
            destinationx = 'g';
        }
        if (positionX == 7) {
            destinationx = 'h';
        }
        cout <<"move: "<<destinationx<<destinationy<<endl;
    }
}

bool movePiece(int fromRow, int fromCol, int toRow, int toCol, char currentPlayer) {
    // function written by sara
    int direction = (currentPlayer == 'b') ? 1 : -1;
    char opponent = (currentPlayer == 'b') ? 'w' : 'b';

    int rowDiff = toRow - fromRow;
    int colDiff = toCol - fromCol;

    if (rowDiff == direction && (colDiff == 1 || colDiff == -1)) {
        if (board[toRow][toCol] == '.') {
            board[toRow][toCol] = currentPlayer;
            board[fromRow][fromCol] = '.';
            return true;
        }
    }

    if (rowDiff == direction * 2 && (colDiff == 2 || colDiff == -2)) {
        int midRow = (fromRow + toRow) / 2;
        int midCol = (fromCol + toCol) / 2;

        if (board[midRow][midCol] == opponent && board[toRow][toCol] == '.') {
            board[toRow][toCol] = currentPlayer;
            board[fromRow][fromCol] = '.';
            board[midRow][midCol] = '.';
            return true;
        }
    }

    return false;
    // function written by sara
}


bool isMandatoryCapture(Move captures[], int count, int fromRow, int fromCol, int toRow, int toCol) {
    // function written by sara
    for (int i = 0; i < count; i++) {
        if (captures[i].fromRow == fromRow &&captures[i].fromCol == fromCol &&captures[i].toRow == toRow &&captures[i].toCol == toCol) {
            return true;
        }
    }
    return false;
    // function written by sara
}


int countPieces(char currentPlayer) {
    // function written by sara
    int count = 0;
    for (int r = 0; r < row; r++) {
        for (int c = 0; c < col; c++) {
            if (board[r][c] == currentPlayer) {
                count++;
            }
        }
    }
    return count;
    // function written by sara
}

bool isGameOver(char &winner)
{
    int blackCount = countPieces('b');
    int whiteCount = countPieces('w');

    if (blackCount == 0)
    {
        winner = 'w';
        return true;
    }

    if (whiteCount == 0)
    {
        winner = 'b';
        return true;
    }

    return false;
}


int main() {

    int choice;
    bool exitProgram = false;

    do {

        cout << "\n============================\n";
        cout << "       CHECKERS GAME\n";
        cout << "===============================\n";

        cout << "\n1. Play Game";
        cout << "\n2. How to Play";
        cout << "\n3. Quit";

        cout << "\n\nEnter your choice: ";
        cin >> choice;

        switch (choice) {

            // CASE 1: PLAY GAME
            case 1: {

                initboard();

                player = 'b';

                bool gameRunning = true;
                char winner;

                while (gameRunning) {

                    printboard();
                    displayPieceCount(board);

                    // Check if game is over
                    if (isGameOver(winner)) {

                        cout << "\nPlayer ";

                        if (winner == 'b')
                            cout << "1 (Black)";
                        else
                            cout << "2 (White)";

                        cout << " wins!\n";

                        break;
                    }

                    // Display current player
                    cout << "\nPlayer ";

                    if (player == 'b')
                        cout << "1 (Black)";
                    else
                        cout << "2 (White)";

                    cout << "'s turn\n";


                    // Find available captures
                    Move captures[64];

                    int captureCount =
                        findCaptures(player, captures);

                    if (captureCount > 0) {

                        cout << "\nMandatory capture!\n";

                        displayCaptures(captures, captureCount);
                    }


                    // Get input
                    string from, to;
                    cout << "\nEnter position of piece (example: d4): ";
                    cin >> from;

                    if (from == "quit") {
                        gameRunning = false;
                        break;
                    }
                    cout << "Enter destination (example: e5): ";
                    cin >> to;
                    // Validate input length
                    if (from.length() != 2 || to.length() != 2) {
                        cout << "\nInvalid input format!\n";
                        continue;
                    }

                    char fromX = from[0];
                    char toX = to[0];

                    int fromY = from[1] - '0';
                    int toY = to[1] - '0';
                    // Validate squares
                    if (!isValidSquare(fromX, fromY) ||
                        !isValidSquare(toX, toY)) {

                        cout << "\nInvalid square!\n";
                        continue;
                    }
                    // Check dark squares
                    if (!isDarkSquare(fromX, fromY) ||
                        !isDarkSquare(toX, toY)) {

                        cout << "\nYou can only use dark squares!\n";
                        continue;
                    }
                    // Check ownership
                    if (!isOwnPiece(fromX, fromY, player)) {
                        cout << "\nYou cannot move this piece!\n";
                        continue;
                    }
                    // Convert coordinates
                    int fromRow, fromCol;
                    int toRow, toCol;
                    convertSquare(fromX, fromY,fromRow, fromCol);

                    convertSquare(toX, toY,toRow, toCol);


                    // Check mandatory capture
                    if (captureCount > 0) {

                        if (!isMandatoryCapture(captures,captureCount, fromRow, fromCol, toRow, toCol)) {

                            cout << "\nYou must capture!\n";
                            continue;
                        }
                    }
                    // Perform move
                    if (movePiece(fromRow, fromCol,toRow, toCol, player)) {

                        cout << "\nMove successful!\n";
                        if (player == 'b') // turn switching
                            player = 'w';
                        else
                            player = 'b';
                    }
                    else {
                        cout << "\nInvalid move! Try again.\n";
                    }
                }
                break;
            }
            case 2: {
                cout << "\n========== HOW TO PLAY ==========\n";
                cout << "\n1. This is a two-player game.";
                cout << "\n2. Player 1 uses black pieces (b).";
                cout << "\n3. Player 2 uses white pieces (w).";
                cout << "\n4. Black moves towards increasing numbers.";
                cout << "\n5. White moves towards decreasing numbers.";
                cout << "\n6. Pieces move one square diagonally.";
                cout << "\n7. Capture by jumping over an opponent.";
                cout << "\n8. Captures are mandatory when available.";
                cout << "\n9. Enter positions using coordinates.";
                cout << "\n   Example: d4";
                cout << "\n10. Type quit during a game to return to menu.";
                cout << "\n\n=================================\n";
                break;
            }
            case 3: {
                cout << "\nThank you for playing Checkers!\n";
                exitProgram = true;
                break;
            }
            default: {
                cout << "\nInvalid choice! Select 1, 2 or 3.\n";
                break;
            }
        }

    } while (exitProgram == false);


    return 0;

}