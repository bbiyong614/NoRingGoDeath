#include "Room.h"

Room::Room(string n) : name(n) {}

// 방의 아스키아트를 출력
void Room::showAsciiArt() {
    cout << asciiArt << "\n";
}

// 아직 조사하지 않은 오브젝트만 번호와 함께 출력
void Room::showObjects() {
    cout << "\n[" << name << "] 조사할 수 있는 곳:\n";
    for (int i = 0; i < (int)objects.size(); i++) {
        if (!objects[i].investigated) { // 이미 조사한 항목은 표시하지 않음
            cout << i + 1 << ". " << objects[i].name << "\n";
        }
    }
}

// 인덱스에 해당하는 오브젝트를 조사 완료 상태로 표시
void Room::markInvestigated(int index) {
    if (index >= 0 && index < (int)objects.size()) {
        objects[index].investigated = true;
    }
}

// 플레이어가 선택한 번호의 오브젝트를 반환
// 범위 밖 입력이면 빈 오브젝트 반환
Object Room::investigate(int choice) {
    if (choice < 1 || choice >(int)objects.size()) {
        cout << "잘못된 선택입니다.\n";
        return Object("", "", false);
    }
    return objects[choice - 1];
}

// 방 이름 반환 (specialInvestigate에서 방 구분에 사용)
string Room::getName() {
    return name;
}