#include "user.h"

// 생성자: HP 20, itemCnt 0으로 초기화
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

// 출력 (<<) 연산자 중복 정의
// “현재 HP는 {GetHP} 이고, 먹은 아이템은 총 {itemCnt}개 입니다”
std::ostream& operator<<(std::ostream& os, const User& user) {
    os << "현재 HP는 " << user.GetHP() << " 이고, 먹은 아이템은 총 " << user.itemCnt << "개 입니다";
    return os;
}

