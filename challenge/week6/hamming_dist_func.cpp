#include <iostream>
#include <string>
using namespace std;

string toLowerStr(string str) {
    // 문자열을 소문자로 변환
    string lowerStr = str;
    // 문자열의 각 문자를 소문자로 변환
    for (char &c : lowerStr) {
        // tolower 함수를 사용하여 소문자로 변환
        c = tolower(c);
    }
    return lowerStr;
}

string toUpperStr(string str) {
    // 문자열을 대문자로 변환
    string upperStr = str;
    // 문자열의 각 문자를 대문자로 변환
    for (char &c : upperStr) {
        // toupper 함수를 사용하여 대문자로 변환
        c = toupper(c);
    }
    return upperStr;
}

int calcHammingDist(string s1, string s2) {
    int count = 0;
    
    s1 = toLowerStr(s1);
    s2 = toLowerStr(s2);

    // 해밍 거리 구하기
    for (int i = 0; i < s1.length(); i++){
        if (s1[i] != s2[i]) {
            count++;
        }
    }
    return count;
}

int main() {
    
    string s1, s2;

    while (true) {
        cout << "DNA1: ";
        cin >> s1;
        cout << "DNA2: ";
        cin >> s2;

        // 길이가 다르면 다시 반복
        if (s1.length() != s2.length()) {
            cout << "오류 : 길이가 다름." << endl;
            continue;
        }
        // 길이가 같으면
        else {
            int hammingDist = calcHammingDist(s1, s2);
            cout << "해밍 거리 : " << hammingDist << endl;
            break;
        }
    }
    return 0;
}