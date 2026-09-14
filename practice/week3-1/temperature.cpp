#include <iostream>
using namespace std;

//미국에서는 화씨 온도를 사용하는데 화씨 온도를 입력했을 때 섭씨 온도로 바꾸는 프로그램을 작성하시오. 섭씨 온도 = (화씨 온도 - 32) * 5 / 9
int main() {
    int fahrenheit;
    cout << "화씨 온도: ";
    cin >> fahrenheit;

    double celsius = (5.0 / 9.0) * (fahrenheit - 32);
    cout << "섭씨 온도 = " << celsius << endl;


    return 0;
}