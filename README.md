# 무궁화 꽃이 피었습니다

C++와 SFML로 만든 미니 게임입니다. 술래가 돌아보기 전에 결승선까지 이동하세요.

## 게임 방법

- **Space**: 게임 시작 또는 결과 화면에서 시작 화면으로 돌아가기
- **오른쪽 방향키**: 앞으로 이동
- 술래가 돌아볼 때 움직이거나 149초가 지나면 패배합니다.
- 결승선에 도착하면 승리합니다. NPC도 함께 이동하며 적발될 수 있습니다.

## 빌드

C++17 컴파일러, CMake 3.16 이상, SFML 2.5 또는 2.6의 graphics, window, system, audio 모듈이 필요합니다. SFML 3은 지원하지 않습니다.

SFML을 설치한 뒤 저장소 루트에서 실행합니다. CMake가 SFML을 찾지 못하면 설치 경로를 지정하세요.

```sh
cmake -S . -B build -DCMAKE_PREFIX_PATH="<SFML 설치 경로>"
cmake --build build --config Release
```

Visual Studio에서는 폴더를 CMake 프로젝트로 열 수 있습니다. Windows에서 공유 라이브러리를 사용한다면 SFML DLL을 실행 파일 옆이나 `PATH`에 두세요.

## 리소스와 실행

**이 저장소에는 이미지, 오디오, 글꼴이 포함되어 있지 않습니다.** 원본 파일을 별도로 준비하여 `assets/` 폴더에 넣어야 합니다. 이름은 대소문자까지 일치해야 합니다.

```text
assets/
├── background.png  press.png     victory.png
├── mymove.png      mydeath.png
├── npcmove.png     npcdeath.png
├── nonsee.png      see.png
├── DS_DIGIB.ttf
├── sou.wav         sou2.wav      sou4.wav      sou8.wav
└── backmusic.wav   degimusic.wav GUNSHOT.wav
```

캐릭터 스프라이트는 100×100 픽셀 프레임을 사용하며 이동은 가로 4프레임, 사망은 가로 6프레임입니다. 리소스의 사용 권한은 별도로 확인하세요.

저장소 루트에서 실행하면 기본적으로 `assets/`를 읽습니다. 다른 경로를 사용하려면 첫 번째 인자로 전달하세요.

```sh
# Windows Visual Studio 생성기
./build/Release/mugunghwa.exe ./assets

# 단일 구성 생성기
./build/mugunghwa ./assets
```

리소스를 읽지 못하면 실패한 파일 경로를 표준 오류에 출력하고 종료합니다.

## 프로젝트 구조

```text
include/Game.h   게임 상태와 리소스 선언
src/Game.cpp     게임 루프, 캐릭터, 술래 및 화면 처리
src/main.cpp     프로그램 진입점
CMakeLists.txt   빌드 설정
```
