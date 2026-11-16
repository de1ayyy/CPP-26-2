// User.h : User 클래스 선언부
#ifndef USER_H
#define USER_H

#include <iostream>

class User {
private:
    int hp;
    int itemCnt; // 아이템 먹은 횟수를 저장하는 변수
public:
    User();
    void DecreaseHP(int dec_hp);
    void IncreaseHP(int inc_hp);
    int GetHP() const;
    int GetItemCnt() const;
    void IncreaseItemCnt(int inc = 1);

    // 출력 (<<) 연산자 중복 정의
    // “현재 HP는 {GetHP} 이고, 먹은 아이템은 총 {itemCnt}개 입니다”
    friend std::ostream& operator<<(std::ostream& os, const User& user);
};

#endif // USER_H

