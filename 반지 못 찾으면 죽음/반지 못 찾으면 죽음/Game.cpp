#include "Game.h"
#include <limits>

Game::Game()
    : turns(12), suspicion(0), hasPliers(false), foundRing(false), turnConsumed(true) {
    rooms.push_back(new LivingRoom());
    rooms.push_back(new StudyRoom());
    rooms.push_back(new Bathroom());
    rooms.push_back(new Bedroom());
    rooms.push_back(new Kitchen());
}

Game::~Game() {
    for (Room* r : rooms) {
        delete r;
    }
}

string Game::getDayPhase(int turn) {
    int index = 12 - turn;
    int day = 3 - (index / 4);
    int phase = index % 4;
    string phaseName;
    switch (phase) {
    case 0: phaseName = "아침"; break;
    case 1: phaseName = "점심"; break;
    case 2: phaseName = "저녁"; break;
    case 3: phaseName = "심야"; break;
    }
    return "D-" + to_string(day) + " " + phaseName;
}

int Game::getTodayTurns(int turn) {
    return (turn - 1) % 4 + 1;
}

void Game::showStartScreen() {
    system("clear");
    cout << "=================================\n";
    cout << "   게임 시작! 애인이 돌아오기 D-3\n";
    cout << "=================================\n";
    cout << "\n반지를 잃어버렸다...\n";
    cout << "애인이 돌아오기 전에 반지를 찾아내야 한다!\n";
    cout << "\n엔터를 누르면 시작합니다...";
    cin.get();
}

void Game::showDayIntro(int turn) {
    system("clear");
    int index = 12 - turn;
    int day = 3 - (index / 4);
    if (index % 4 == 0) {
        cout << "=============================\n";
        if (day > 0) cout << "오늘은 D-" << day << " 입니다.\n";
        else cout << "오늘은 엔딩 당일입니다!\n";
        cout << "=============================\n";
        cout << "\n엔터를 누르면 게임을 계속합니다...";
        cin.get();
    }
}

void Game::showHistory() {
    system("clear");
    cout << "=== 조사 기록장 ===\n";
    if (history.empty()) {
        cout << "아직 조사한 기록이 없습니다.\n";
    }
    else {
        for (auto& entry : history) {
            cout << "- " << entry << "\n";
        }
    }
    cout << "\n엔터를 누르면 돌아갑니다...";
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    cin.get();
}

// Object를 참조로 받아 description 수정이 기록에 반영되도록 함
void Game::specialInvestigate(Room* current, Object& result) {

    if (current->getName() == "거실" && result.name == "소파") {
        if (turns > 8) {
            cout << "소파 위에 먼지가 뒹굴어다닌다. 아.. 분명 여기서 잠시 뺐던 것 같은데..\n";
        }
        else {
            cout << "소파 틈에서 카페 영수증이 발견되었다.\n";
            cout << "아메리카노 2000원, 조각케이크 6000원... 분명 커피는 잘 못마셨던 것 같은데..\n";
        }
    }
    else if (current->getName() == "서재" && result.name == "책상 서랍") {
        cout << "USB를 노트북에 꽂아 살펴볼까? (Y/N): ";
        char choice; cin >> choice;
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        if (choice == 'Y' || choice == 'y') {
            if (getTodayTurns(turns) > 1) {
                cout << "회사에서 썼던 듯한 발표자료들이 들어있다. 열심히 살고있네.\n";
                turns--;  // 추가 행동이므로 즉시 차감
            }
            else {
                cout << "밤이 너무 깊었다. 내일 다시 시도해보자.\n";
            }
        }
        else {
            cout << "허락없이 남의 물건에 손대는 것은 나쁜 일이다.\n";
        }
    }
    else if (current->getName() == "서재" && result.name == "노트북") {
        cout << "노트북은 잠금 상태입니다. 힌트: Happy Birthday\n";
        cout << "비밀번호를 입력하세요(숫자 4자리): ";
        string pw; cin >> pw;
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        if (pw == "0615") {
            if (getTodayTurns(turns) > 1) {
                result.description = "노트북이 풀렸다. 호텔 예약 메일과 카톡 발견...\n"
                    "\"이젠 모든 준비 다 끝났네! 들키지만 않으면 되겠다. 미리 축하한다!\"\n";
                cout << result.description << "\n";
            }
            else {
                cout << "밤이 너무 깊었다. 내일 다시 시도해보자.\n";
            }
        }
        else {
            cout << "비밀번호가 틀렸습니다.\n";
            cout << "\n엔터를 누르면 이전 화면으로 돌아갑니다...";
            cin.get();
            return;
        }
        cout << "\n엔터를 누르면 이전 화면으로 돌아갑니다...";
        cin.get();
    }
    else if (current->getName() == "안방" && result.name == "협탁") {
        cout << "잠겨 있다. 아마 비밀번호가 우리 처음 만났던 날 이었던 것 같은데..\n";
        cout << "비밀번호를 입력하세요(숫자 8자리): ";
        string pw; cin >> pw;
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        if (pw == "20250303") {
            cout << "협탁이 열렸다! 팬치가 들어있다. 어딘가에 쓸 수 있을지도?\n";
            hasPliers = true;
        }
        else {
            cout << "비밀번호가 틀렸다. 다시 시도해보자.\n";
            cout << "\n엔터를 누르면 이전 화면으로 돌아갑니다...";
            cin.get();
            return;
        }
    }
    else if (current->getName() == "화장실" && result.name == "배수구") {
        if (hasPliers) {
            cout << "무엇인가 반짝이는게 보인다. 설마..\n";
            cout << "배수구를 열어보자...\n";
            cout << "그냥 병뚜껑이었다. 허무하네.\n";
            turnConsumed = true;
        }
        else {
            cout << "도구가 필요할 거 같다. 안방에 있었던 것 같은데...\n";
            turnConsumed = false;
        }
    }
    else if (current->getName() == "주방" && result.name == "싱크대") {
        cout << "무엇인가 들어가 있는 거 같다.\n";
        if (hasPliers) {
            cout << "반지를 발견했다! 아.. 여기 있었구나! 다행이다!\n";
            foundRing = true;
            cout << "\n반지를 찾았는데 계속 조사를 진행할까요? (Y/N): ";
            char choice; cin >> choice;
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            if (choice == 'N' || choice == 'n') {
                turns = 0;
                turnConsumed = false; // turns=0 으로 루프 종료, 중복 차감 방지
            }
            else {
                turnConsumed = true;
            }
        }
        else {
            cout << "이곳을 열려면 도구가 필요할 거 같다. 안방에 있었던 것 같은데...\n";
            turnConsumed = false;
        }
    }
    else {
        // 일반 오브젝트: description 출력
        cout << result.description << "\n";
    }
}

void Game::play() {
    showStartScreen();

    while (turns > 0) {
        showDayIntro(turns);

        system("clear");
        cout << houseMap << "\n";
        cout << "현재 시점: " << getDayPhase(turns) << "\n";
        cout << "남은 턴: " << turns << "\n";
        cout << "오늘 남은 턴: " << getTodayTurns(turns) << "\n";
        if (hasPliers) cout << "[아이템] 팬치 보유 중\n";
        cout << "\n어느 방을 조사할까요?\n";

        for (int i = 0; i < (int)rooms.size(); i++) {
            cout << i + 1 << ". " << rooms[i]->getName() << "\n";
        }
        cout << (int)rooms.size() + 1 << ". 기록장 열람\n";
        cout << "\n방 번호를 입력하세요: ";

        int roomChoice;
        cin >> roomChoice;
        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        if (roomChoice == (int)rooms.size() + 1) {
            showHistory();
            continue;
        }
        if (roomChoice < 1 || roomChoice >(int)rooms.size()) {
            cout << "\n잘못된 선택입니다.\n";
            continue;
        }

        Room* current = rooms[roomChoice - 1];

        system("clear");
        current->showAsciiArt();
        current->showObjects();

        cout << "\n몇 번을 조사하시겠습니까? : ";
        int objChoice;
        cin >> objChoice;
        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        Object result = current->investigate(objChoice);
        if (result.name.empty()) continue; // 잘못된 선택

        // 기본값: 턴 소모
        turnConsumed = true;

        // 특별 조사 실행 (turnConsumed 변경 가능)
        specialInvestigate(current, result);

        // 조사 완료 표시
        current->markInvestigated(objChoice - 1);

        // 기록 추가
        history.push_back("[" + current->getName() + "] "
            + result.name + " → " + result.description);

        // 의심 카운트
        if (result.suspicious) suspicion++;

        // 아이템 획득 (택배상자 팬치)
        if (result.givesItem && result.itemName == "팬치") hasPliers = true;

        // 턴 감소
        if (turnConsumed && turns > 0) turns--;

        cout << "\n계속하려면 엔터를 누르세요...";
        cin.get();
    }
}

void Game::showEnding() {
    system("clear");
    cout << "=============================\n";
    cout << "오늘은 엔딩 당일입니다!\n";
    cout << "=============================\n";
    cout << "\n엔터를 누르면 엔딩을 확인합니다...";
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    cin.get();

    system("clear");
    cout << "\n=== 엔딩 ===\n";
    if (suspicion >= 5 && foundRing) {
        cout << "반지도 찾고, 진실도 알게 되었다.\n";
        cout << "애인이 돌아왔을 때, 당신은 무슨 말을 할까?\n";
    }
    else if (suspicion >= 5) {
        cout << "반지는 못 찾았지만... 의심만 가득 남았다.\n";
        cout << "애인이 돌아왔을 때, 당신은 무슨 표정을 지을까?\n";
    }
    else if (foundRing) {
        cout << "반지를 찾았다! 다행이다.\n";
        cout << "애인이 돌아오면 기쁘게 맞이할 수 있겠다.\n";
    }
    else {
        cout << "반지를 끝내 못 찾았다...\n";
        cout << "애인이 돌아오는 날, 어떻게 말하지?\n";
    }
}