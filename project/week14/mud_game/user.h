// user.h : User, Magician, Warrior 클래스 선언부
#ifndef USER_H
#define USER_H

#include <iostream>

// 요구사항 1. User를 인터페이스(추상 클래스)로 변경하고 필요한 부분 모두 수정하기
class User {
protected:
  int hp;
  int itemCnt; // 아이템 먹은 횟수를 저장하는 변수
public:
  User();
  virtual ~User() = default;

  void DecreaseHP(int dec_hp);
  void IncreaseHP(int inc_hp);
  int GetHP() const;
  int GetItemCnt() const;
  void IncreaseItemCnt(int inc = 1);

  // 순수 가상 함수 정의 (User를 추상 클래스/인터페이스로 변경)
  virtual void doAttack() = 0;

  // 출력 (<<) 연산자 중복 정의
  // “현재 HP는 {GetHP} 이고, 먹은 아이템은 총 {itemCnt}개 입니다”
  friend std::ostream &operator<<(std::ostream &os, const User &user);
};

// User 클래스를 상속받는 Magician 클래스
class Magician : public User {
public:
  Magician();
  // doAttack 함수 재정의 (“마법 사용” 출력)
  void doAttack() override;
};

// User 클래스를 상속받는 Warrior 클래스
class Warrior : public User {
public:
  Warrior();
  // doAttack 함수 재정의 (“베기 사용” 출력)
  void doAttack() override;
};

#endif // USER_H
