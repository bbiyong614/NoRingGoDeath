#pragma once
#include "Room.h"

// Room을 상속받은 각 방 클래스 선언
// 실제 오브젝트 배치는 각 .cpp의 setup()에서 이루어짐

class LivingRoom : public Room {
public:
    LivingRoom();
    void setup() override;
};

class StudyRoom : public Room {
public:
    StudyRoom();
    void setup() override;
};

class Bathroom : public Room {
public:
    Bathroom();
    void setup() override;
};

class Bedroom : public Room {
public:
    Bedroom();
    void setup() override;
};

class Kitchen : public Room {
public:
    Kitchen();
    void setup() override;
};