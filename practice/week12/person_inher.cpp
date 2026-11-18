#include <iostream>
#include <string>
using namespace std;

class Person {
     // 기본적으로 private
protected:
    string address;
    string name;

    void SetName(string name) {
        this->name = name;
    }
    
};
class Student : public Person {
public: 
    using Person::SetName;

    void SetAddress(string add) {
        address = add;
    }

    string GetAddress() {
        return address;
    }

    string GetName() {
        return name;
    }
};

int main() {
    Student obj;
    obj.SetName("미수");
    obj.SetAddress("서울시 종로구 1번지");
    cout << obj.GetAddress() << endl;
    cout << obj.GetName() << endl;
    return 0;
}