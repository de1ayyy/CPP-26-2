#include <iostream>
using namespace std;

class Circle {
public:
    double radius; // 반지름
    string color; // 색상

    double calcArea() { // 면적 계산 멤버 함수
        return 3.14 * radius * radius;
    }
};

int main() {
    Circle pizza1, pizza2;

    pizza1.radius = 100;
    pizza1.color = "yello";
    cout << "피자1의 면적: " << pizza1.calcArea() << endl;

    pizza2.radius = 200;
    pizza2.color = "white";
    cout << "피자2의 면적: " << pizza2.calcArea() << endl;
    return 0;
}