#include <iostream>
using namespace std;

// 리모컨 인터페이스 정의
class RemoteControl {
public:
  // 순수 가상 함수 정의
  virtual void TurnON() = 0; // 가전 제품을 켠다.
  virtual void TurnOFF() = 0;

  // 가상 소멸자 추가 (인터페이스 필수 권장)
  virtual ~RemoteControl() = default;
};

// TV 클래스 정의 (public 상속 명시)
class Television : public RemoteControl {
public:
  void TurnON() override { cout << "TV가 켜졌습니다." << endl; }
  void TurnOFF() override { cout << "TV가 꺼졌습니다." << endl; }
};

// 냉장고 클래스 정의 (public 상속 명시)
class Refrigerator : public RemoteControl {
public:
  void TurnON() override { cout << "냉장고가 켜졌습니다." << endl; }
  void TurnOFF() override { cout << "냉장고가 꺼졌습니다." << endl; }
};

int main() {
  // TV를 켜고 끄는 동작을 인터페이스를 통해 수행
  RemoteControl *remoteTV = new Television();
  remoteTV->TurnON();
  remoteTV->TurnOFF();

  // 냉장고를 켜고 끄는 동작을 인터페이스를 통해 수행
  RemoteControl *remoteRefrigerator = new Refrigerator();
  remoteRefrigerator->TurnON();
  remoteRefrigerator->TurnOFF();

  // 각각 delete 수행
  delete remoteTV;
  delete remoteRefrigerator;

  return 0;
}