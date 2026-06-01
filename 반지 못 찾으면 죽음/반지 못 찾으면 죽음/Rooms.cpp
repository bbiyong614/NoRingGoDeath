#include "Rooms.h"

// ==================== 거실 ====================
LivingRoom::LivingRoom() : Room("거실") {
    asciiArt = R"(
 .   .-="""""""""""=-.
     | . . . . . . . |
     | .'.'.'.'.'.'. |
    ()____ _____ ____()
    ||____I_____I____||
    ||_______________||
jgs  W               W
)";
    setup();
}

void LivingRoom::setup() {
    // suspicious=true 항목은 조사 시 의심 카운트 증가
    objects.push_back(Object("소파", "", true));
    objects.push_back(Object("TV 장", "처음보는 휴대폰 충전 케이블이 있다. ...이런 타입을 쓰는 전자제품이 집에 있던가?", true));
    objects.push_back(Object("쓰레기통", "구겨진 영수증과 메모, 그리고 옷 태그가 버려져있다. 옷태그를 살펴보니 평소 애인의 사이즈 보다 한 치수 큰 사이즈이다. 요새 살이 좀 쪘었나?", true));
    // givesItem=true, itemName="팬치" → 조사 시 팬치 획득
    objects.push_back(Object("택배 상자", "배수구 청소용 도구를 샀던 흔적이 남아있다. 얼른 나머지도 정리해야지!", false, true, "팬치"));
}

// ==================== 서재 ====================
StudyRoom::StudyRoom() : Room("서재") {
    asciiArt = R"(
.--.                   .---.
   .---|__|           .-.     |~~~|
.--|===|--|_          |_|     |~~~|--.
|  |===|  |'\     .---!~|  .--|   |--|
|%%|   |  |.'\    |===| |--|%%|   |  |
|%%|   |  |\.'\   |   | |__|  |   |  |
|  |   |  | \  \  |===| |==|  |   |  |
|  |   |__|  \.'\ |   |_|__|  |~~~|__|
|  |===|--|   \.'\|===|~|--|%%|~~~|--|
^--^---'--^    `-'`---^-^--^--^---'--' hjw
)";
    setup();
}

void StudyRoom::setup() {
    objects.push_back(Object("책장", "<<여행의 끝>>, <<말 할 수 없는 비밀>>.. 못보던 책들이 보인다. 새로 샀나보다.", true));
    objects.push_back(Object("책상 서랍", "USB가 꽂혀 있다. 노트북에 꽂아볼까?", false));
    objects.push_back(Object("노트북", "잠금 상태이다. 힌트가 필요할 것 같다.", true));
    // 출장 복귀일에 표시된 동그라미 → 의심과 무관한 단서
    objects.push_back(Object("캘린더", "6월 달력이다. 애인의 생일인 6월 15일에는 하트가, 출장기간의 마지막날에는 동그라미가 표시되어있다. 왜 표시했지? 집에 돌아오는 것이 기뻤나보다.", false));
}

// ==================== 화장실 ====================
Bathroom::Bathroom() : Room("화장실") {
    asciiArt = R"(
   .__   .-".
(o\"\  |  |
   \_\ |  |
  _.---:_ |
 ("-..-" /
  "-.-" /
    /   |
    "--"  AsH
)";
    setup();
}

void Bathroom::setup() {
    objects.push_back(Object("세면대", "치약과 칫솔, 양치 컵이 놓여있다. 그냥 평범한 세면대이다.", false));
    objects.push_back(Object("거울 수납장", "처음 보는 향수가 눈에 띈다. 딱히 향수에 관심이 있던 것 같지는 않았는데..", true));
    objects.push_back(Object("세탁 바구니", "못 보던 후드집업이 들어가 있다. 평소 애인이 입던 옷보다 묘하게 커보인다.", true));
    // 배수구: 팬치 있을 때 specialInvestigate에서 별도 처리
    objects.push_back(Object("배수구", "뭔가 반짝이는 게 보이는 것 같기도 하다. 열 도구가 필요할 것 같다.", false));
}

// ==================== 안방 ====================
Bedroom::Bedroom() : Room("안방") {
    asciiArt = R"(
      /|__________/|
    .// /       .//|
    |/_/________|//|
    |_|_________|/
VK  |           |
)";
    setup();
}

void Bedroom::setup() {
    objects.push_back(Object("침대 밑", "둘이 보았던 영화 팜플렛이 떨어져 있다. 이 영화 재밌었는데..", false));
    // 협탁: 비밀번호 잠금 → specialInvestigate에서 별도 처리
    objects.push_back(Object("협탁", "잠겨 있다. 비밀번호가 있는 것 같다.", false));
    objects.push_back(Object("옷장", "브랜드 쇼핑백이 보인다. 언제 산거지? 괜히 남의 물건을 뒤지는 기분이라 더 열어보진 않았다.", true));
    objects.push_back(Object("베개", "자는 새에 나도 모르게 반지를 뺐었나? 주변을 찾아보았지만 아무 것도 나오지 않았다.", false));
}

// ==================== 주방 ====================
Kitchen::Kitchen() : Room("주방") {
    asciiArt = R"(
 ____________
<____________>
|            |
|            |
|            |
 \          /
  \________/
      ||
      ||
   ___||___
  /   ||   \
  \________/
)";
    setup();
}

void Kitchen::setup() {
    objects.push_back(Object("냉장고", "한쪽에는 \"싱크대 청소 고마워!\" 귀여운 메모가, 한 쪽에는 우리가 사귀기 시작했던 날 찍었던 사진이 붙어있다. 2025년 3월 3일.. 벌써 1년이 넘었네!", false));
    objects.push_back(Object("찬장", "그릇들과 레트로트 식품들이 있다. 오늘 밥은 라면이나 먹을까?", false));
    // 싱크대: 팬치 있을 때 반지 발견 → specialInvestigate에서 별도 처리
    objects.push_back(Object("싱크대", "배수구 쪽에 뭔가 걸려 있는 것 같다. 도구가 있으면 꺼낼 수 있을 것 같다.", false));
}