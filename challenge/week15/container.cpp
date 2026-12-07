#include <iostream>
#include <map>
#include <queue>
#include <set>
#include <stack>
#include <string>
#include <vector>
using namespace std;
int main() {
  vector<string> students = {"Kim", "Lee", "Park", "Kim", "Choi", "Lee"};
  queue<string> q;
  stack<string> st;
  set<string> s;
  map<string, int> m;
  // TODO 1: 각 컨테이너에 데이터 저장

  for (auto &name : students) {
    q.push(name);
    st.push(name);
    s.insert(name);
    m[name]++;
  }
  // TODO 2: 각 컨테이너의 데이터를 출력
  cout << "[vector] 전체 수강 신청 기록: " << endl;
  for (const auto &name : students) {
    cout << name << " ";
  }
  cout << endl;

  cout << "[queue] 신청 순서대로 출력: " << endl;
  while (!q.empty()) {
    cout << q.front() << " ";
    q.pop();
  }
  cout << endl;

  cout << "[stack] 최근 신청 역순 출력: "<< endl;
  while (!st.empty()) {
    cout << st.top() << " ";
    st.pop();
  }
  cout << endl;

  cout << "[set] 중복 제외 학생 명단: "<<endl;
  for (const auto &name : s) {
    cout << name << " ";
  }
  cout << endl;

  cout << "[map] 학생별 수강 신청 횟수:" << endl;
  for (const auto &entry : m) {
    cout << entry.first << ": " << entry.second << endl;
  }

  return 0;
}