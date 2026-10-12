#include <iostream>
#include <string>
using namespace std;

int main() {
    string s;
    cout << "주민등록번호를 입력하세요 : ";
    cin >> s;

    cout << "-이 제거된 주민등록번호 : ";
    // '-' 문자를 제거하고 출력
    for (char c : s) {
        // '-' 문자를 건너뛰고 출력
        if (c =='-'){
            continue;
        }
        // '-' 문자가 아닌 경우에만 출력
        cout << c;
    }
    cout << endl;

    return 0;
}