#include <iostream>
#include <string>
using namespace std;

int main() {
    string s1, s2;
    int count = 0;

    cout << "DNA1: ";
    cin >> s1;
    cout << "DNA2: ";
    cin >> s2;

    // 길이가 다르면 오류 메시지 출력
    if (s1.length() != s2.length()) {
        cout << "오류 : 길이가 다름" << endl;
    }
    // 길이가 같으면 해밍 거리 계산
    else {
        // 해밍 거리 계산
        for (int i = 0; i < s1.length(); i++){
            if (s1[i] != s2[i]){
                count++;
            }
        }
        cout << "해밍 거리 : " << count << endl;
    }
    return 0;
}