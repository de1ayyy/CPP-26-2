// User.h : User 클래스 선언부
#ifndef USER_H
#define USER_H

class User {
private:
    int hp;
public:
    User();
    void DecreaseHP(int dec_hp);
    void IncreaseHP(int inc_hp);
    int GetHP();
};

#endif // USER_H