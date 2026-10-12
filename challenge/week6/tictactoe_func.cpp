#include <iostream>
#include <limits>
using namespace std;

// 전역 변수 
const int numCell = 3;
char board[numCell][numCell];

// 3번 블록 함수화
bool isValidMove(int x, int y) {
    if (x >= numCell || y >= numCell) {
        cout << x << ", " << y << ": ";
        cout << "x와 y 둘 중 하나가 칸을 벗어납니다." << endl;
        return false;
    }
    if (board[x][y] != ' ') {
        cout << x << ", " << y << ": ";
        cout << "이미 차 있는 칸입니다." << endl;
        return false;
    }
    return true;
}

// [5번 블록] 보드판 출력
void printBoard() {
    for (int i = 0; i < numCell; i++) {
        cout << "---|---|---" << endl;
        for (int j = 0; j < numCell; j++) {
            cout << board[i][j];
            if (j == numCell - 1) break;
            cout << "  |";
        }
        cout << endl;
    }
    cout << "---|---|---" << endl;
}

// [6번 블록] 빙고 체크 (currentUser만 매개변수로 받음)
bool checkBingo(char currentUser) {
    for (int i = 0; i < numCell; i++) {
        if (board[i][0] == currentUser && board[i][1] == currentUser && board[i][2] == currentUser) {
            cout << "가로에 모두 돌이 놓였습니다!: " << currentUser << "번 유저의 승리입니다." << endl;
            return true;
        }
        if (board[0][i] == currentUser && board[1][i] == currentUser && board[2][i] == currentUser) {
            cout << "세로에 모두 돌이 놓였습니다!: " << currentUser << "번 유저의 승리입니다." << endl;
            return true;
        }
    }
    if (board[0][0] == currentUser && board[1][1] == currentUser && board[2][2] == currentUser) {
        cout << "대각선에 모두 돌이 놓였습니다!: " << currentUser << "번 유저의 승리입니다." << endl;
        return true;
    }
    if (board[0][2] == currentUser && board[1][1] == currentUser && board[2][0] == currentUser) {
        cout << "대각선에 모두 돌이 놓였습니다!: " << currentUser << "번 유저의 승리입니다." << endl;
        return true;
    }
    return false;
}

// [7번 블록] 모든 칸이 찼는지 체크
bool checkBoardFull() {
    for (int i = 0; i < numCell; i++) {
        for (int j = 0; j < numCell; j++) {
            if (board[i][j] == ' ') return false;
        }
    }
    cout << "모든 칸이 다 찼습니다. 종료합니다. " << endl;
    return true;
}

int main() {
    int x, y;

    // 보드판 초기화
    for (x = 0; x < numCell; x++) {
        for (y = 0; y < numCell; y++) {
            board[x][y] = ' ';
        }
    }

    int k = 0;
    char currentUser = 'X';
    while (true) {
        // 1번 블록: 현재 유저 표시
        switch (k % 2) {
            case 0:
                cout << "1번 유저(X)의 차례입니다 -> ";
                currentUser = 'X';
                break;
            case 1:
                cout << "2번 유저(O)의 차례입니다 -> ";
                currentUser = 'O';
                break;
        }

        cout << "(x, y) 좌표를 입력하세요: ";
        cin >> x >> y;

        // 3번 블록 함수 호출
        if (!isValidMove(x, y)) continue;

        board[x][y] = currentUser;

        // 5번 블록 함수 호출
        printBoard();
        k++;

        // 6번 블록 함수 호출
        if (checkBingo(currentUser)) break;

        // 7번 블록 함수 호출
        if (checkBoardFull()) break;
    }
    return 0;
}
