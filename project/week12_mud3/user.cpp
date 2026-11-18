#include "user.h"
using namespace std;

// User 기본 생성자: HP 20, itemCnt 0으로 초기화
User::User() {
    hp = 20;
    itemCnt = 0;
}

void User::DecreaseHP(int dec_hp) {
    hp -= dec_hp;
}

void User::IncreaseHP(int inc_hp) {
    hp += inc_hp;
}

int User::GetHP() const {
    return hp;
}

int User::GetItemCnt() const {
    return itemCnt;
}

// 아이템 먹은 횟수 추가
void User::IncreaseItemCnt(int inc) {
    itemCnt += inc;
}

// User 클래스 doAttack 함수 (“공격합니다” 출력)
void User::doAttack() {
    cout << "공격합니다" << endl;
}

// 출력 (<<) 연산자 중복 정의
// “현재 HP는 {GetHP} 이고, 먹은 아이템은 총 {itemCnt}개 입니다”
ostream& operator<<(ostream& os, const User& user) {
    os << "현재 HP는 " << user.GetHP() << " 이고, 먹은 아이템은 총 " << user.itemCnt << "개 입니다";
    return os;
}

// Magician 생성자
Magician::Magician() : User() {
}

// Magician 클래스: doAttack 함수 재정의 (“마법 사용” 출력)
void Magician::doAttack() {
    cout << "마법 사용" << endl;
}

// Warrior 생성자
Warrior::Warrior() : User() {
}

// Warrior 클래스: doAttack 함수 재정의 (“베기 사용” 출력)
void Warrior::doAttack() {
    cout << "베기 사용" << endl;
}

