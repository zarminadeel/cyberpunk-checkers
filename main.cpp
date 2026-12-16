//checkers board game
#include <iostream>
#include <fstream>
#include <string>
#include <cstdlib>
#include <cctype>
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


int quietMoves = 0; // count moves for draw detection

bool returnToMenu = false;
bool resigned = false; //true if a player wants to quit
char resignationWinner = ' '; // stores b/w for a player if they want to quit the game

void initboard();
void printboard();
void displayPieceCount(char brd[][8]);
bool isDarkSquare(char x, int y);
bool isValidSquare(char x, int y);
void convertSquare(char x, int y, int &indexX, int &indexY);
bool isPieceOfPlayer(char piece, char currentPlayer);
bool isOwnPiece(char x, int y, char currentPlayer);
bool isPromotionMove(char piece, int toRow);
int findCaptures(char currentPlayer, Move captures[]);
string squareName(int r, int c);
void displayCaptures(Move captures[], int count);
bool movePiece(int fromRow, int fromCol, int toRow, int toCol, char currentPlayer);
bool isMandatoryCapture(Move captures[], int count, int fromRow, int fromCol, int toRow, int toCol);
int countPieces(char currentPlayer);
bool hasCaptureFrom(int r, int c, char currentPlayer);
bool hasLegalMove(char currentPlayer);
bool isGameOver(char &winner);
bool saveGame(const string &fileName);
bool validateLoadedBoard(char loadedBoard[8][8], char loadedPlayer);
bool loadGame(const string &fileName);
void restoreTurn(char savedBoard[8][8], char savedPlayer, int savedQuietMoves);
bool parseSquare(const string &square, int &r, int &c);
void showHelp();
bool playHumanTurn();
void playComputerTurn();
void startGame(bool versusComputer);
void clearInputLine();


int turn = 1; // first turn for player1 has black moves
void initboard() {
    for (int r=0; r<row; r++) {
        for (int c=0; c<col; c++) {
            board[r][c]=((r+c)%2==1)?'.':' ';
        }
    }
    for (int r=0; r<3; r++) {
        for (int c=0; c<col; c++) {
            if((r+c)%2==1) {
                board[r][c]='w';
            }
        }
    }
    for (int r=5; r<row; r++) {
        for (int c=0; c<col; c++) {
            if ((r+c)%2==1) {
                board[r][c]='b';
            }
        }
    }
    player = 'b';
    quietMoves = 0;
}
void printboard() {
    system("cls");
    cout<<"  ";
    char alpha = 'a';
    for (int c=0; c<col; c++) {
        cout<<char(alpha + c)<<" ";
    }
    cout<<endl;
    cout<<"  ";
    for (int b=0; b<col; b++) {
        cout<<"--";
    }
    cout<<endl;
    for (int r=0; r<row; r++) {
        cout<<r<<"|";
        for (int c=col; c > 0; c++) {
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
// in all function parameters 'x' is row and 'y' is col.
bool isDarkSquare(char x, int y) {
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
bool isPieceOfPlayer(char piece, char currentPlayer) {
    if (currentPlayer == 'b') return piece == 'b' || piece == 'B';
    if (currentPlayer == 'w') return piece == 'w' || piece == 'W';
    return false;
}

bool isOwnPiece(char x, int y, char currentPlayer) {
    int indexX; int indexY;
    if (!isValidSquare(x, y)) return false;
    convertSquare(x, y, indexX, indexY);
    return isPieceOfPlayer(board[indexX][indexY], currentPlayer);
}

bool isPromotionMove(char piece, int toRow) {
    if ((piece == 'b' && toRow == 0) || (piece == 'w' && toRow == 7)) {
        return true;
    }
    return false;
}

int findCaptures(char currentPlayer, Move captures[]) {
    int direction = 0;
    int oppX, oppY, destinationX, destinationY;
    int count = 0;
    char opponent, currentKing, opponentKing;

    if (currentPlayer == 'b')
    {
        direction = 1;
        opponent = 'w';
        opponentKing = 'W';
        currentKing = 'B';
    }
    else
    {
        direction = -1;
        opponent = 'b';
        opponentKing = 'B';
        currentKing = 'W';
    }

    for (int i = 0; i < 8; i++)
    {
        for (int j = 0; j < 8; j++)
        {

            if (board[i][j] == currentPlayer)
            {
                // check left
                oppX = i + direction;
                oppY = j - 1;

                destinationX = i + direction * 2;
                destinationY = j - 2;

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
                oppX = i + direction;
                oppY = j + 1;

                destinationX = i + direction * 2;
                destinationY = j + 2;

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
            if (board[i][j] == currentKing)
            {
                // check backward left
                oppX = i - direction;
                oppY = j - 1;

                destinationX = i - direction * 2;
                destinationY = j - 2;

                if (oppX >= 0 && oppX < 8 && oppY >= 0 && oppY < 8 && destinationX >= 0 && destinationX < 8 && destinationY >= 0 && destinationY < 8)
                {
                    if ((board[oppX][oppY] == opponent || board[oppX][oppY] == opponentKing) && board[destinationX][destinationY] == '.')
                    {
                        captures[count].fromCol = j;
                        captures[count].fromRow = i;
                        captures[count].toCol = destinationY;
                        captures[count].toRow = destinationX;

                        count++;
                    }
                }

                // check backward right
                oppX = i - direction;
                oppY = j + 1;

                destinationX = i - direction * 2;
                destinationY = j + 2;

                if (oppX >= 0 && oppX < 8 && oppY >= 0 && oppY < 8 && destinationX >= 0 && destinationX < 8 && destinationY >= 0 && destinationY < 8)
                {
                    if ((board[oppX][oppY] == opponent || board[oppX][oppY] == opponentKing) && board[destinationX][destinationY] == '.')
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
string squareName(int r, int c) {
    string result;
    result += char('a' + c);
    result += char('0' + (8 - r));
    return result;
}

void displayCaptures(Move captures[], int count) {
    cout << count << " capture move(s) available:\n";
    for (int i = 0; i < count; i++) {
        cout << "  " << squareName(captures[i].fromRow, captures[i].fromCol)
             << " -> " << squareName(captures[i].toRow, captures[i].toCol) << "\n";
    }
}

bool movePiece(int fromRow, int fromCol, int toRow, int toCol, char currentPlayer) {
    if (fromRow < 0 || fromRow >= 8 || fromCol < 0 || fromCol >= 8 || toRow < 0 || toRow >= 8 || toCol < 0 || toCol >= 8) return false;
    char piece = board[fromRow][fromCol];
    if (!isPieceOfPlayer(piece, currentPlayer)) return false;
    if (board[toRow][toCol] != '.') return false;
    int rowDiff = toRow - fromRow;
    int colDiff = toCol - fromCol;
    if (abs(rowDiff) != abs(colDiff)) return false;
    bool isKing = (piece == 'B' || piece == 'W');
    int direction = (currentPlayer == 'b') ? -1 : 1;

    // normal move
    if (abs(rowDiff) == 1) {
        if (abs(colDiff) != 1) return false;
        if (!isKing && rowDiff != direction) return false;

        board[toRow][toCol] = piece;
        board[fromRow][fromCol] = '.';

        if (isPromotionMove(piece, toRow)) {
            board[toRow][toCol] = (currentPlayer == 'b') ? 'B' : 'W';
        }
        return true;
    }

    // capture move
    if (abs(rowDiff) == 2) {
        if (abs(colDiff) != 2) return false;
        if (!isKing && rowDiff != direction * 2) return false;

        int midRow = (fromRow + toRow) / 2;
        int midCol = (fromCol + toCol) / 2;
        char middlePiece = board[midRow][midCol];

        bool opponent = (currentPlayer == 'b')
            ? (middlePiece == 'w' || middlePiece == 'W')
            : (middlePiece == 'b' || middlePiece == 'B');

        if (!opponent) return false;

        board[toRow][toCol] = piece;
        board[fromRow][fromCol] = '.';
        board[midRow][midCol] = '.';

        if (isPromotionMove(piece, toRow)) {
            board[toRow][toCol] = (currentPlayer == 'b') ? 'B' : 'W';
        }
        return true;
    }
    return false;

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

bool hasCaptureFrom(int r, int c, char currentPlayer) {
    Move captures[64]; // arra of move to store 64 possiable capture moves.
    int count = findCaptures(currentPlayer, captures);
    for (int i = 0; i < count; i++) {
        if (captures[i].fromRow == r && captures[i].fromCol == c) return true;
    }
    return false;
}

bool hasLegalMove(char currentPlayer) {
    Move captures[64];
    if (findCaptures(currentPlayer, captures) > 0) return true;

    int directions[4][2] = {{-1, -1}, {-1, 1}, {1, -1}, {1, 1}};
    for (int r = 0; r < 8; r++) {
        for (int c = 0; c < 8; c++) {
            char piece = board[r][c];
            if (!isPieceOfPlayer(piece, currentPlayer)) continue;

            bool king = (piece == 'B' || piece == 'W');
            for (int d = 0; d < 4; d++) {
                int dr = directions[d][0];
                int dc = directions[d][1];
                if (!king) {
                    if (currentPlayer == 'b' && dr != -1) continue;
                    if (currentPlayer == 'w' && dr != 1) continue;
                }
                int nr = r + dr, nc = c + dc;
                if (nr >= 0 && nr < 8 && nc >= 0 && nc < 8 &&
                    board[nr][nc] == '.') return true;
            }
        }
    }
    return false;
}



bool isGameOver(char &winner){
    if (countPieces('b') == 0 || !hasLegalMove('b')) {
        winner = 'w';
        return true;
    }
    if (countPieces('w') == 0 || !hasLegalMove('w')) {
        winner = 'b';
        return true;
    }
    return false;
}

bool saveGame(const string &fileName) {
    ofstream out(fileName.c_str());
    if (!out) return false;

    out << player << " " << quietMoves << "\n";
    for (int r = 0; r < 8; r++) {
        for (int c = 0; c < 8; c++)
            out << ((board[r][c] == ' ') ? '#' : board[r][c]);
        out << "\n";
    }
    return true;
}

bool validateLoadedBoard(char loadedBoard[8][8], char loadedPlayer) {
    if (loadedPlayer != 'b' && loadedPlayer != 'w') return false;
    int blackCount = 0, whiteCount = 0;

    for (int r = 0; r < 8; r++) {
        for (int c = 0; c < 8; c++) {
            char p = loadedBoard[r][c];
            if ((r + c) % 2 == 0) {
                if (p != ' ') return false;
            } else {
                if (p != '.' && p != 'b' && p != 'B' && p != 'w' && p != 'W')
                    return false;
            }
            if (p == 'b' || p == 'B') blackCount++;
            if (p == 'w' || p == 'W') whiteCount++;
        }
    }
    return blackCount <= 12 && whiteCount <= 12;
}

bool loadGame(const string &fileName) {
    ifstream in(fileName.c_str());
    if (!in) return false;

    char loadedPlayer;
    int loadedQuietMoves;
    char loadedBoard[8][8];

    if (!(in >> loadedPlayer >> loadedQuietMoves)) return false;
    if (loadedQuietMoves < 0 || loadedQuietMoves > 80) return false;

    for (int r = 0; r < 8; r++) {
        string line;
        if (!(in >> line) || line.length() != 8) return false;
        for (int c = 0; c < 8; c++)
            loadedBoard[r][c] = (line[c] == '#') ? ' ' : line[c];
    }

    if (!validateLoadedBoard(loadedBoard, loadedPlayer)) return false;

    for (int r = 0; r < 8; r++)
        for (int c = 0; c < 8; c++)
            board[r][c] = loadedBoard[r][c];

    player = loadedPlayer;
    quietMoves = loadedQuietMoves;
    return true;
}

void restoreTurn(char savedBoard[8][8], char savedPlayer, int savedQuietMoves) {
    for (int r = 0; r < 8; r++) {
        for (int c = 0; c < 8; c++) {
            board[r][c] = savedBoard[r][c];
        }
    }
    player = savedPlayer;
    quietMoves = savedQuietMoves;
}

bool parseSquare(const string &square, int &r, int &c) {
    if (square.length() != 2) return false;
    char file = (char)tolower((unsigned char)square[0]);
    if (square[1] < '1' || square[1] > '8') return false;
    if (file < 'a' || file > 'h') return false;

    int rank = square[1] - '0';
    if (!isValidSquare(file, rank) || !isDarkSquare(file, rank)) return false;
    convertSquare(file, rank, r, c);
    return true;
}

void showHelp() {
    cout << "\nCHECKERS RULES\n"
         << "1. Black (b) moves first; white (w) moves second.\n"
         << "2. Enter a move as two squares, for example: b6 c5\n"
         << "3. Men move one diagonal square forward.\n"
         << "4. Kings (B and W) move diagonally in either direction.\n"
         << "5. Captures are compulsory. Enter the complete jump chain on one line,\n"
         << "   for example: b6 d4 f2.\n"
         << "6. A piece reaching the far row becomes a king and its turn ends.\n"
         << "7. Commands during your turn: save, undo, resign, quit.\n"
         << "8. A player wins if the opponent has no pieces or no legal move.\n"
         << "9. A draw occurs after 40 moves by each side with no capture and\n"
         << "   no man movement (80 qualifying half-moves).\n\n";
}

bool playHumanTurn() {
    Move captures[64];
    int captureCount = findCaptures(player, captures);

    if (captureCount > 0) {
        cout << "\nMandatory capture! Available captures:\n";
        displayCaptures(captures, captureCount);
    }

    cout << "\nEnter move path (example: b6 c5), or save / resign / quit:\n> ";
    string line;
    getline(cin, line);
    if (line.empty()) return false;

    string lowerLine = line;
    for (size_t i = 0; i < lowerLine.size(); i++)
        lowerLine[i] = (char)tolower((unsigned char)lowerLine[i]);

    if (lowerLine == "quit") {
        returnToMenu = true;
        return false;
    }
    if (lowerLine == "save") {
        cout << (saveGame("checkers_save.txt")
                 ? "Game saved to checkers_save.txt.\n"
                 : "Could not save the game.\n");
        return false;
    }
    if (lowerLine == "resign") {
        resignationWinner = (player == 'b') ? 'w' : 'b';
        resigned = true;
        return false;
    }

    // Read up to 13 squares (enough for a complete capture chain).
    string path[13];
    int rows[13], cols[13];
    int pathCount = 0;
    int position = 0;

    while (position < (int)line.length()) {
        while (position < (int)line.length() &&
               (line[position] == ' ' || line[position] == '\t')) {
            position++;
        }
        if (position >= (int)line.length()) break;

        int start = position;
        while (position < (int)line.length() &&
               line[position] != ' ' && line[position] != '\t') {
            position++;
        }

        if (pathCount >= 13) {
            cout << "Too many squares in one move.\n";
            return false;
        }
        path[pathCount] = line.substr(start, position - start);
        pathCount++;
    }

    if (pathCount < 2) {
        cout << "Enter at least a starting square and destination.\n";
        return false;
    }

    for (int i = 0; i < pathCount; i++) {
        if (!parseSquare(path[i], rows[i], cols[i])) {
            cout << "Invalid square: " << path[i] << ". Use dark squares a1-h8.\n";
            return false;
        }
    }

    if (!isPieceOfPlayer(board[rows[0]][cols[0]], player)) {
        cout << "The starting square does not contain your piece.\n";
        return false;
    }

    bool firstIsCapture = (abs(rows[1] - rows[0]) == 2);
    if (captureCount > 0) {
        if (!firstIsCapture ||
            !isMandatoryCapture(captures, captureCount,
                                rows[0], cols[0], rows[1], cols[1])) {
            cout << "You must make one of the listed captures.\n";
            return false;
        }
    }

    if (firstIsCapture && pathCount < 3) {
        // A second jump may not be required; checked after the first capture.
    } else if (!firstIsCapture && pathCount != 2) {
        cout << "A normal move contains exactly two squares.\n";
        return false;
    }

    char savedBoard[8][8];
    for (int r = 0; r < 8; r++) {
        for (int c = 0; c < 8; c++) {
            savedBoard[r][c] = board[r][c];
        }
    }
    char savedPlayer = player;
    int savedQuietMoves = quietMoves;

    bool madeCapture = false;
    bool movedMan = (board[rows[0]][cols[0]] == 'b' ||
                     board[rows[0]][cols[0]] == 'w');
    int currentRow = rows[0], currentCol = cols[0];

    for (int i = 1; i < pathCount; i++) {
        int nextRow = rows[i], nextCol = cols[i];
        bool thisIsCapture = (abs(nextRow - currentRow) == 2);

        if (i == 1 && captureCount > 0 && !thisIsCapture) {
            cout << "A capture is compulsory.\n";
            restoreTurn(savedBoard, savedPlayer, savedQuietMoves);
            return false;
        }
        if (!movePiece(currentRow, currentCol, nextRow, nextCol, player)) {
            cout << "Illegal move in the path: " << path[i - 1]
                 << " -> " << path[i] << ". Entire turn cancelled.\n";
            restoreTurn(savedBoard, savedPlayer, savedQuietMoves);
            return false;
        }

        if (thisIsCapture) madeCapture = true;
        currentRow = nextRow;
        currentCol = nextCol;

        // Promotion ends the turn immediately.
        char movedPiece = board[currentRow][currentCol];
        bool justPromoted = movedMan && isPromotionMove(
            (player == 'b') ? 'b' : 'w', currentRow) &&
            (movedPiece == 'B' || movedPiece == 'W') &&
            i < pathCount - 1;

        if (justPromoted) {
            cout << "Promotion ends the turn; remove extra squares from the path.\n";
            restoreTurn(savedBoard, savedPlayer, savedQuietMoves);
            return false;
        }

        if (madeCapture) {
            Move nextCaptures[64];
            int nextCount = findCaptures(player, nextCaptures);
            bool canContinue = false;
            for (int j = 0; j < nextCount; j++) {
                if (nextCaptures[j].fromRow == currentRow &&
                    nextCaptures[j].fromCol == currentCol) canContinue = true;
            }

            if (canContinue && i == pathCount - 1) {
                cout << "You must complete the multi-jump. Another capture is available from "
                     << squareName(currentRow, currentCol) << ".\n";
                restoreTurn(savedBoard, savedPlayer, savedQuietMoves);
                return false;
            }
            if (canContinue && i < pathCount - 1) {
                bool nextPairIsCapture =
                    abs(rows[i + 1] - currentRow) == 2 &&
                    abs(cols[i + 1] - currentCol) == 2;
                if (!nextPairIsCapture) {
                    cout << "The next part of the chain must also be a capture.\n";
                    restoreTurn(savedBoard, savedPlayer, savedQuietMoves);
                    return false;
                }
            }
            if (!canContinue && i < pathCount - 1) {
                cout << "No further capture is available; remove extra squares.\n";
                restoreTurn(savedBoard, savedPlayer, savedQuietMoves);
                return false;
            }
        } else if (i < pathCount - 1) {
            cout << "A normal move cannot contain a chain.\n";
            restoreTurn(savedBoard, savedPlayer, savedQuietMoves);
            return false;
        }
    }

    if (madeCapture || movedMan) quietMoves = 0;
    else quietMoves++;

    player = (player == 'b') ? 'w' : 'b';
    cout << "Move completed.\n";
    return true;
}

void playComputerTurn() {
    Move captures[64];
    int captureCount = findCaptures(player, captures);

    if (captureCount > 0) {
        Move chosen = captures[0];
        int r = chosen.fromRow, c = chosen.fromCol;
        bool captured = false;
        bool movedMan = (board[r][c] == 'b' || board[r][c] == 'w');

        while (true) {
            Move available[64];
            int availableCount = findCaptures(player, available);
            bool found = false;
            Move next;

            for (int i = 0; i < availableCount; i++) {
                if (available[i].fromRow == r && available[i].fromCol == c) {
                    next = available[i];
                    found = true;
                    break;
                }
            }
            if (!found) break;

            movePiece(r, c, next.toRow, next.toCol, player);
            r = next.toRow;
            c = next.toCol;
            captured = true;

            char p = board[r][c];
            if (isPromotionMove((player == 'b') ? 'b' : 'w', r) &&
                (p == 'B' || p == 'W')) break;
        }

        if (captured || movedMan) quietMoves = 0;
        cout << "Computer captures: " << squareName(chosen.fromRow, chosen.fromCol)
             << " to " << squareName(r, c) << "\n";
    } else {
        int directions[4][2] = {{-1, -1}, {-1, 1}, {1, -1}, {1, 1}};
        bool moved = false;
        for (int r = 0; r < 8 && !moved; r++) {
            for (int c = 0; c < 8 && !moved; c++) {
                char p = board[r][c];
                if (!isPieceOfPlayer(p, player)) continue;
                bool king = (p == 'B' || p == 'W');
                for (int d = 0; d < 4 && !moved; d++) {
                    int dr = directions[d][0], dc = directions[d][1];
                    if (!king) {
                        if (player == 'b' && dr != -1) continue;
                        if (player == 'w' && dr != 1) continue;
                    }
                    int nr = r + dr, nc = c + dc;
                    if (nr >= 0 && nr < 8 && nc >= 0 && nc < 8 &&
                        board[nr][nc] == '.') {
                        bool wasMan = (p == 'b' || p == 'w');
                        movePiece(r, c, nr, nc, player);
                        if (wasMan) quietMoves = 0;
                        else quietMoves++;
                        cout << "Computer moves " << squareName(r, c)
                             << " to " << squareName(nr, nc) << "\n";
                        moved = true;
                    }
                }
            }
        }
    }
    player = (player == 'b') ? 'w' : 'b';
}

void startGame(bool versusComputer) {
    bool gameRunning = true;
    char winner = ' ';
    returnToMenu = false;
    resigned = false;
    resignationWinner = ' ';

    while (gameRunning) {
        printboard();
        displayPieceCount(board);

        if (isGameOver(winner)) {
            cout << "\nPlayer " << ((winner == 'b') ? "1 (Black)" : "2 (White)")
                 << " wins!\n";
            break;
        }
        if (quietMoves >= 80) {
            cout << "\nThe game is a draw: 40 moves by each side without a capture "<< "or a man moving. :|\n";
            break;
        }

        cout << "\nPlayer " << ((player == 'b') ? "1 (Black)" : "2 (White)")
             << "'s turn.\n";

        if (versusComputer && player == 'w') {
            playComputerTurn();
            continue;
        }

        if (!playHumanTurn()) {
            if (resigned) {
                cout << "Player "
                     << ((resignationWinner == 'b') ? "1 (Black)" : "2 (White)")
                     << " wins by resignation. yayyy! \n";
                gameRunning = false;
            } else if (returnToMenu || cin.eof()) {
                gameRunning = false;
            }
            // Save, undo, and invalid input simply leave the same turn active.
        }
    }
}

void clearInputLine() {
    cin.clear();
    cin.ignore(10000, '\n');
}

int main() {

    int choice;
    bool exitProgram = false;

    do {
        cout << "\n============================\n";
        cout << "       CHECKERS GAME\n";
        cout << "===============================\n";

        cout << "1. Two players\n";
        cout << "2. Play against computer\n";
        cout << "3. Load saved game (two players)\n";
        cout << "4. How to play\n";
        cout << "5. Quit\n";
        cout << "\n\nEnter your choice: ";
        cin >> choice;

        if (!(cin >> choice)) {
            if (cin.eof()) {
                cout << "\nInput ended. Exiting Checkers. byeeee!\n";
                break;
            }

            cout << "Please enter a number from 1 to 5. :0\n";
            clearInputLine();
            continue;
        }
        clearInputLine();
        switch (choice) {

            case 1: {
                initboard();
                startGame(false);
                break;
            }
            case 2: {
                initboard();
                startGame(true);
                break;
            }
            case 3: {
                if (loadGame("checkers_save.txt")) {
                    cout << "Game loaded successfully. : ))\n";
                    startGame(false);
                } else {
                    cout << "Could not load a valid game from checkers_save.txt. :((\n";
                }
                break;
            }
            case 4: {
                showHelp();
                break;
            }
            case 5: {
                cout << "Thank you for playing Checkers!\n";
                exitProgram = true;
                break;

            }
            default: {
                cout << "\nInvalid choice! Select the above choicees.\n";
                break;
            }
        }

    } while (exitProgram == false);


    return 0;

}