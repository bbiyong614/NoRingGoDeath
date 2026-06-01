#pragma once
#include <string>
using namespace std;

// 방 안에 배치된 조사 가능한 오브젝트 구조체
struct Object {
    string name;        // 오브젝트 이름 (목록에 표시됨)
    string description; // 조사 시 출력되는 설명 텍스트
    bool suspicious;    // true면 조사 시 의심 카운트(suspicion) 증가
    bool givesItem;     // true면 조사 시 아이템 획득
    string itemName;    // 획득하는 아이템 이름
    bool investigated;  // 이미 조사했는지 여부 (조사한 항목은 목록에서 숨김)

    // 기본값: 의심 없음, 아이템 없음, 미조사
    Object(string n, string d, bool s = false, bool g = false, string i = "")
        : name(n), description(d), suspicious(s), givesItem(g), itemName(i), investigated(false) {
    }
};