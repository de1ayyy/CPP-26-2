#include <iostream>
#include <time.h>
using namespace std;

int main() {
    srand(time(NULL)); //random 함수 관련 설정

    int answer = rand() %100; //정답
    int tries = 0;

    int guess; //사용자 입력 저장 변수

    cout << "정답을 추측하여 보시오:";
    do {
        cin >> guess;
        tries++;

        if (guess > answer)
            cout << "제시한 정수가 높습니다." << endl;
        else if (guess < answer)
            cout << "제시한 정수가 낮습니다." << endl;
        else
            cout << "축하합니다. 시도 횟수 =" << tries <<  endl;
    } while (guess != answer);
    return 0;
}