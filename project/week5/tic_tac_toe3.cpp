#include <iostream>
#include <limits>
using namespace std;

int main() {
    const int numCell = 3;
    char board[numCell][numCell]{};
    int x, y;

    // 보드판 초기화
    for (x = 0; x < numCell; x++) {
        for (y = 0; y < numCell; y++) {
            board[x][y] = ' ';
        }
    }

    // 게임하는 코드
    int k = 0; // 누구 차례인지 체크하기 위한 변수
    char currentUser = 'O';
    while (true) {
        // 1. 누구 차례인지 출력
        // 입력: k = 현재 턴 번호
        // 결과: 현재 플레이어의 차례와 기호(O, X, △) 출력
        switch (k % 3) { // 설명: k를 3으로 나눈 나머지로 세 명의 플레이어 중 누구 차례인지 결정
            case 0:
                cout << "1번 유저(O)의 차례입니다 -> ";
                currentUser = 'O';
                break;
            case 1:
                cout << "2번 유저(X)의 차례입니다 -> ";
                currentUser = 'X';
                break;
            case 2:
                cout << "3번 유저(T)의 차례입니다 -> ";
                currentUser = 'T';
                break;
        }

        // 2. 좌표 입력 받기 (기존 코드와 동일)
        // 입력: 사용자로부터 x, y 좌표 입력 받음
        // 결과: x, y 변수에 좌표 값 저장
        // 설명: 플레이어가 돌을 놓을 위치의 x, y 좌표를 입력받음
        cout << "(x, y) 좌표를 입력하세요: ";
        cin >> x >> y;

        // 3. 입력 받은 좌표의 유효성 체크 (기존 코드와 동일))
        // 입력: x = 좌표 x 값, y = 좌표 y 값, numCell = 가로/세로 칸 개수
        // 결과: 칸을 놓을 수 없는 이유를 출력, 출력 후 while문 초반으로 이동
        // 설명: 사용자가 입력한 좌표가 게임 판을 벗어나는지 if로 체크하고, 사용자가 입력한 좌표에 돌이 이미 있는지 if로 체크
        if (x >= numCell || y >= numCell) {
            cout << x << ", " << y << ": ";
            cout << "x와 y 둘 중 하나가 칸을 벗어납니다." << endl;
            continue;
        }
        if (board[x][y] != ' ') {
            cout << x << ", " << y << ": ";
            cout << "이미 차 있는 칸입니다." << endl;
            continue;
        }

        // 4. 입력 받은 좌표에 현재 유저의 돌 놓기 (기존 코드와 동일)
        // 입력: x = 좌표 x 값, y = 좌표 y 값, currentUser = 현재 플레이어 기호
        // 결과: board[x][y]에 현재 플레이어의 기호 저장
        // 설명: 유효성 검사를 통과한 좌표에 현재 플레이어의 돌을 놓음
        board[x][y] = currentUser; //아까 입력한 위치에 해당 플레이어 돌을 놓기 위함

        // 5. 현재 보드 판 출력 (기존 코드와 동일)
        // 입력: board = 현재 게임 판 상태, numCell = 가로/세로 칸 개수
        // 결과: 현재 게임 판을 화면에 출력
        // 설명: 이중 for문으로 게임 판의 모든 칸을 순회하며 출력하고, 각 칸 사이에 구분선(|)을 넣고, 각 행 위아래에 구분선(---)을 출력
        for (int i = 0; i < numCell; i++) {
            cout << "---|---|---" << endl;
            for (int j = 0; j < numCell; j++) {
                cout << board[i][j];
                if (j == numCell -1){
                    break;
                }
                cout << "  |";
            }
            cout << endl;
        }
        cout << "---|---|---" << endl;
        k++;

        // 6. 빙고 시 승자 출력 후 종료
        // 입력: board = 현재 게임 판 상태, currentUser = 현재 플레이어 기호, numCell = 칸 개수
        // 결과: 승리 조건 만족 시 승자 출력 후 게임 종료
        // 설명: 가로, 세로, 대각선에 같은 기호가 모두 놓였는지 체크하는데, for문으로 모든 가로줄과 세로줄을 체크하고, 대각선 2개는 별도로 체크
        bool isBingo = false;
        for (int i = 0; i < numCell; i++) {
            // 가로 체크
            if (board[i][0] == currentUser && board[i][1] == currentUser && board[i][2] == currentUser) {
                isBingo = true;
                cout << "가로에 모두 돌이 놓였습니다! " << currentUser << "번 유저의 승리입니다." << endl;
                break;
            // 세로 체크
            } else if (board[0][i] == currentUser && board[1][i] == currentUser && board[2][i] == currentUser) {
                isBingo = true;
                cout << "세로에 모두 돌이 놓였습니다! " << currentUser << "번 유저의 승리입니다." << endl;
                break;
            // 대각선 체크
            } else if (board[0][0] == currentUser && board[1][1] == currentUser && board[2][2] == currentUser) {
                isBingo = true;
                cout << "대각선에 모두 돌이 놓였습니다! " << currentUser << "번 유저의 승리입니다." << endl;
                break;
            } else if (board[0][2] == currentUser && board[1][1] == currentUser && board[2][0] == currentUser) {
                isBingo = true;
                cout << "대각선에 모두 돌이 놓였습니다! " << currentUser << "번 유저의 승리입니다." << endl;
                break;
            }
        }

        if (isBingo) {
            break;
        }

        // 7. 모든 칸이 차면 종료되는 기능 추가
        // 입력: board = 현재 게임 판 상태, numCell = 칸 개수
        // 결과: 모든 칸이 찼으면 무승부 메시지 출력 후 게임 종료
        // 설명: 이중 for문으로 게임 판의 모든 칸을 순회하고, 빈 칸(' ')이 하나라도 있으면 isFull = false로 설정하고, 모든 칸이 차 있으면 isFull = true로 게임 종료
        bool isFull = true;
        for (int i = 0; i < numCell; i++) {
            for (int j = 0; j < numCell; j++) {
                if (board[i][j] == ' ') {
                    isFull = false;
                    break;
                }
            }
            if (!isFull) {
                break;
            }
        }

        if (isFull) {
            cout << "모든 칸이 다 찼습니다. 종료합니다. " << endl;
            break;
        }
    }
    return 0;
}
