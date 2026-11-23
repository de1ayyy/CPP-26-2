#include <iostream>
#include <stdlib.h>
using namespace std;

int main() {
    const int numCell = 10;
    int numList[numCell][numCell];

    // 2차원 배열에 난수 저장
    for (int i = 0; i < numCell; i++){
        for (int j = 0; j < numCell; j++){
            int elem = rand() % 100 + 1;
            numList[i][j] = elem;
            cout << i << "," << j << ": " << elem << " \n";
        }
        cout << endl;
    }

    cout << endl;

    int max;
    int maxI;
    int maxJ;

    //큰 값과 그 위치 찾는 코드
    max = numList[0][0];
    maxI = 0;
    maxJ = 0;
    for (int i = 0; i < numCell; i++){
        for (int j = 0; j < numCell; j++){
            if (numList[i][j] > max){
                max = numList[i][j];
                maxI = i;
                maxJ = j;   
            }
        }
    }

    cout << "가장 큰 값은" << max << "이고, i와 j는 각각 " << maxI << ", " << maxJ << "입니다." << endl;
    cout << "검증 결과: " << numList[maxI][maxJ] << endl;

    return 0;
}
