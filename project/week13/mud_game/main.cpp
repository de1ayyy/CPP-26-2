#include <iostream>
#include <string>
#include <vector>
#include "user.h"
using namespace std;

const int mapX = 5;
const int mapY = 5;

// 사용자 정의 함수
bool checkXY(int user_x, int mapX, int user_y, int mapY);
void displayMap(const vector<vector<int>>& map, int user_x, int user_y);
bool checkGoal(const vector<vector<int>>& map, int user_x, int user_y);
void checkState(const vector<vector<int>>& map, int user_x, int user_y);

// User 객체를 체크하는 함수
bool CheckUser(const User& user);

// 메인 함수
int main() {
	// 0은 빈 공간, 1은 아이템, 2는 적, 3은 포션, 4는 목적지
	// 맵 배열을 2차원 벡터로 선언 및 초기화
	vector<vector<int>> map = {
		{0, 1, 2, 0, 4},
		{1, 0, 0, 2, 0},
		{0, 0, 0, 0, 0},
		{0, 2, 3, 0, 0},
		{3, 0, 0, 0, 2}
	};

	// 유저의 위치를 저장할 변수
	int user_x = 0; // 가로 번호
	int user_y = 0; // 세로 번호
	int user_choice = 0; // 사용자가 선택한 직업 번호

	// 요구 사항 2. 게임 시작 시 직업(Magician, Warrior)을 선택하게 하고, 선택에 따라 상향 형변환 후 게임 진행
	User* currentUser = nullptr;
	string currentUserName = "";

	cout << "게임을 시작합니다. Magician과 Warrior 중 하나를 선택하세요." << endl;
	cout << "선택 (1: Magician, 2: Warrior): ";
	cin >> user_choice;

	if (user_choice == 1) {
		cout << "Magician을 선택했습니다." << endl;
		currentUser = new Magician(); // Magician 객체 생성 및 상향 형변환
		currentUserName = "Magician";
	}
	else if (user_choice == 2) {
		cout << "Warrior를 선택했습니다." << endl;
		currentUser = new Warrior(); // Warrior 객체 생성 및 상향 형변환
		currentUserName = "Warrior";
	}
	else {
		cout << "잘못된 입력입니다. 기본값으로 Magician을 선택합니다." << endl;
		currentUser = new Magician();
		currentUserName = "Magician";
	}

	// 게임 시작 전 초기 지도 1회 출력
	displayMap(map, user_x, user_y);

	// 게임 시작 (한 유저만 게임 진행)
	while (1) { // 사용자에게 계속 입력받기 위해 무한 루프

		// 사용자의 입력을 저장할 변수
		string user_input = "";
		// 이번 입력으로 실제 이동했는지 표시함
		bool moved = false;

		// 현재 유저 정보 및 HP 출력
		cout << "[" << currentUserName << "] 현재 HP : " << currentUser->GetHP();
		cout << "\t" << "명령어를 입력하세요 (상,하,좌,우,지도,종료,정보,공격): ";
		cin >> user_input;

		if (user_input == "상" || user_input == "up") {
			// 위로 한 칸 올라가기
			user_y -= 1;
			bool inMap = checkXY(user_x, mapX, user_y, mapY);
			if (inMap == false) {
				cout << "맵을 벗어났습니다. 다시 돌아갑니다." << endl;
				user_y += 1;
			}
			else {
				cout << "위로 한 칸 올라갑니다." << endl;
				currentUser->DecreaseHP(1); // 이동 성공 시 체력 1 감소함
				moved = true; // 이동 성공 표시함
				displayMap(map, user_x, user_y);
			}
		}
		else if (user_input == "하" || user_input == "down") {
			// 아래로 한 칸 내려가기
			user_y += 1;
			bool inMap = checkXY(user_x, mapX, user_y, mapY);
			if (inMap == false) {
				cout << "맵을 벗어났습니다. 다시 돌아갑니다." << endl;
				user_y -= 1;
			}
			else {
				cout << "아래로 한 칸 내려갑니다." << endl;
				currentUser->DecreaseHP(1); // 이동 성공 시 체력 1 감소함
				moved = true; // 이동 성공 표시함
				displayMap(map, user_x, user_y);
			}
		}
		else if (user_input == "좌" || user_input == "left") {
			// 왼쪽으로 이동하기
			user_x -= 1;
			bool inMap = checkXY(user_x, mapX, user_y, mapY);

			if (inMap == false) {
				cout << "맵을 벗어났습니다. 다시 돌아갑니다." << endl;
				user_x += 1;
			}
			else {
				cout << "왼쪽으로 이동합니다." << endl;
				currentUser->DecreaseHP(1); // 이동 성공 시 체력 1 감소함
				moved = true; // 이동 성공 표시함
				displayMap(map, user_x, user_y);
			}
		}
		else if (user_input == "우" || user_input == "right") {
			// 오른쪽으로 이동하기
			user_x += 1;
			bool inMap = checkXY(user_x, mapX, user_y, mapY);
			if (inMap == false) {
				cout << "맵을 벗어났습니다. 다시 돌아갑니다." << endl;
				user_x -= 1;
			}
			else {
				cout << "오른쪽으로 이동합니다." << endl;
				currentUser->DecreaseHP(1); // 이동 성공 시 체력 1 감소함
				moved = true; // 이동 성공 표시함
				displayMap(map, user_x, user_y);
			}
		}
		else if (user_input == "지도" || user_input == "map") {
			// 지도 보여주기 함수 호출
			displayMap(map, user_x, user_y);
		}
		else if (user_input == "정보" || user_input == "info") {
			// “정보” 입력 시 cout << *currentUser << endl; 로 현재 사용자 정보 보여줌
			cout << *currentUser << endl;
		}
		else if (user_input == "공격" || user_input == "attack") {
			// 현재 유저의 doAttack 함수 호출 (다형성)
			currentUser->doAttack();
		}
		else if (user_input == "종료" || user_input == "exit" || user_input == "quit") {
			cout << "종료합니다." << endl;
			break;
		}
		else {
			cout << "잘못된 입력입니다." << endl;
			continue;
		}

		// 이동했을 때만 현재 칸 메시지 출력 및 HP / 아이템 / 공격 처리함
		// map 값을 바꾸지 않으므로 적과 포션은 사라지지 않음
		if (moved) {
			checkState(map, user_x, user_y);

			if (map[user_y][user_x] == 1) {
				currentUser->IncreaseItemCnt(); // 아이템이 있는 위치에 도달하였을 때 itemCnt 1 추가
			}
			else if (map[user_y][user_x] == 2) {
				currentUser->doAttack(); // 적을 만나면 공격 수행 (Magician: "마법 사용", Warrior: "베기 사용")
				currentUser->DecreaseHP(2); // 적을 만나면 HP 2 감소함
				cout << "HP가 2 줄어듭니다." << endl;
			}
			else if (map[user_y][user_x] == 3) {
				currentUser->IncreaseHP(2); // 포션을 만나면 HP 2 증가함
				cout << "HP가 2 증가했습니다." << endl;
			}
		}

		// HP가 0 이하면 실패 메시지 출력 후 게임 종료함
		// 목적지 체크보다 먼저 확인해 도착과 동시에 HP가 0이 되면 실패 처리함
		bool userAlive = CheckUser(*currentUser);
		if (userAlive == false) {
			cout << currentUserName << "의 HP가 0 이하가 되었습니다. 실패했습니다." << endl;
			cout << "게임을 종료합니다." << endl;
			break;
		}
		// 목적지에 도달했는지 체크
		bool finish = checkGoal(map, user_x, user_y);
		if (finish == true) {
			cout << currentUserName << "이(가) 목적지에 도착했습니다! 축하합니다!" << endl;
			cout << "게임을 종료합니다." << endl;
			break;
		}
	}

	// 동적 할당된 메모리 해제
	delete currentUser;

	return 0;
}


// 지도와 사용자 위치 출력하는 함수 (2차원 벡터 사용)
void displayMap(const vector<vector<int>>& map, int user_x, int user_y) {
	for (int i = 0; i < mapY; i++) {
		for (int j = 0; j < mapX; j++) {
			if (i == user_y && j == user_x) {
				cout << " USER |"; // 양 옆 1칸 공백
			}
			else {
				int posState = map[i][j];
				switch (posState) {
				case 0:
					cout << "      |"; // 6칸 공백
					break;
				case 1:
					cout << "아이템|";
					break;
				case 2:
					cout << "  적  |"; // 양 옆 2칸 공백
					break;
				case 3:
					cout << " 포션 |"; // 양 옆 1칸 공백
					break;
				case 4:
					cout << "목적지|";
					break;
				}
			}
		}
		cout << endl;
		cout << " -------------------------------- " << endl;
	}
}

// 이동하려는 곳이 유효한 좌표인지 체크하는 함수
bool checkXY(int user_x, int mapX, int user_y, int mapY) {
	bool checkFlag = false;
	if (user_x >= 0 && user_x < mapX && user_y >= 0 && user_y < mapY) {
		checkFlag = true;
	}
	return checkFlag;
}

// 유저의 위치가 목적지인지 체크하는 함수
bool checkGoal(const vector<vector<int>>& map, int user_x, int user_y) {
	// 목적지 도착하면
	if (map[user_y][user_x] == 4) {
		return true;
	}
	return false;
}

// 무기/갑옷, 포션, 적을 만났을 때 메시지 출력 함수
// 현재 칸의 map 값이 아이템(1), 적(2), 포션(3)일 때 해당 메시지 출력함
void checkState(const vector<vector<int>>& map, int user_x, int user_y) {
	int posState = map[user_y][user_x];
	switch (posState) {
	case 1:
		cout << "아이템이 있습니다." << endl;
		break;
	case 2:
		cout << "적이 있습니다." << endl;
		break;
	case 3:
		cout << "포션이 있습니다." << endl;
		break;
	}
}

// User 객체의 HP를 체크하는 함수
// HP가 0 이하면 false, 그 외에는 true 반환함
bool CheckUser(const User& user) {
	if (user.GetHP() <= 0) {
		return false;
	}
	return true;
}
