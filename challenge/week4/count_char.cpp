//영문자를 입력받고, 영문자들의 자음과 모음의 개수를 세는 프로그램
#include <iostream>
using namespace std;

int main(){
    int vowel = 0;
    int consonant = 0;
    cout << "영문자를 입력하고, ctrl+d를 치세요." << endl;

    char ch;
    
    while (cin >> ch) {
        switch (ch) {
            case 'a': case 'e': case 'i': case 'o': case 'u': case 'A': case 'E': case 'I': case 'O': case 'U':
                vowel++;
                break;
            default:
                consonant++;
                break;
        }
    }
    cout << "모음: " << vowel << endl;
    cout << "자음: " << consonant << endl;
    return 0;
}