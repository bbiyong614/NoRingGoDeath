#pragma once
#include <string>
#include <vector>
#include <iostream>
#include "Object.h"
using namespace std;

// 모든 방의 기반이 되는 추상 클래스
// 각 구체적인 방(거실, 서재 등)은 이 클래스를 상속받아 setup()을 구현함
class Room {
protected:
    string name;            // 방 이름 (화면 출력 및 조건 분기에 사용)
    string asciiArt;        // 방 입장 시 표시할 아스키아트 문자열
    vector<Object> objects; // 이 방에 배치된 조사 가능한 오브젝트 목록

public:
    Room(string n);
    virtual ~Room() {} // 파생 클래스 소멸 시 메모리 누수 방지용 가상 소멸자

    virtual void setup() = 0;           // 순수 가상 함수: 파생 클래스에서 오브젝트 초기화
    void showAsciiArt();                // 방의 아스키아트 출력
    void showObjects();                 // 미조사 오브젝트 목록 출력
    void markInvestigated(int index);   // 특정 오브젝트를 조사 완료 처리
    Object investigate(int choice);     // 선택한 번호의 오브젝트 반환
    string getName();                   // 방 이름 반환
};