#include <iostream>
using namespace std;

//최대한의 사탕 사기
int main() {
    int money, candyPrice;
    cout << "현재 가지고 있는 돈: ";
    cin >> money;
    cout << "캔디의 가격: ";
    cin >> candyPrice;

    int candyCount = money / candyPrice;
    int remainingMoney = money % candyPrice;

    cout << "최대로 살 수 있는 캔디 = " << candyCount << endl;
    cout << "캔디 구입 후 남은 돈 = " << remainingMoney << endl;

    return 0;
}