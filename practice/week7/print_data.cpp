#include <iostream>
#include <string>
using namespace std;

class PrintData {
public:
    // 오버로딩된 print 함수들
    void print(int i) { cout << i << endl; }
    void print(double f) { cout << f << endl;}
    void print(string s) { cout << s << endl; }
};

int main() {
    PrintData obj;

    obj.print(1); // 정수 출력
    obj.print(3.14); // 실수 출력
    obj.print("Hello, World!"); // 문자열 출력
    return 0;
}