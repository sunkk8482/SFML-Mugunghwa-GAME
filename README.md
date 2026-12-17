# 무궁화 꽃이 피었습니다

술래가 돌아보기 전에 결승선까지 달려가는 C++ 미니 게임입니다. SFML로 화면과 사운드를 구현했습니다.

![벚꽃이 핀 학교 운동장을 배경으로 한 게임 시작 화면 아트](assets/press.png)

*게임 시작 화면에 사용되는 원본 이미지입니다. 실제 화면에는 제목과 조작 안내가 함께 표시됩니다.*

## 게임 방법

제한 시간 149초 안에 결승선에 도착하면 승리합니다. 술래가 멜로디를 마치고 돌아볼 때 움직이면 탈락합니다. NPC도 함께 이동하며 술래에게 적발될 수 있습니다.

| 키 | 동작 |
| --- | --- |
| `Space` | 게임 시작 / 결과 화면에서 시작 화면으로 돌아가기 |
| `→` | 앞으로 이동 |

## 실행하기

### Windows에서 실행

이 PC에서 이미 Release 빌드를 마쳤다면 프로젝트 폴더의 **`게임 실행.bat`**을 더블 클릭하거나 `build/Release/mugunghwa.exe`를 직접 실행하세요. 다른 위치나 PC로 옮길 때는 실행 파일, DLL, `assets` 폴더가 함께 들어 있는 `build/Release` 폴더 전체를 복사해야 합니다.

`build/`는 Git에 포함되지 않습니다. 저장소를 새로 내려받았다면 아래 방법으로 먼저 빌드하세요.

### 소스에서 빌드

다음 도구와 라이브러리가 필요합니다.

- C++17을 지원하는 컴파일러
- CMake 3.16 이상
- SFML 2.5 또는 2.6: graphics, window, system, audio 모듈 (SFML 3 미지원)

SFML을 설치한 뒤 프로젝트 루트에서 실행합니다. CMake가 SFML을 찾지 못하면 설치 경로를 지정하세요.

```sh
cmake -S . -B build -DCMAKE_PREFIX_PATH="<SFML 설치 경로>"
cmake --build build --config Release
```

Visual Studio에서는 프로젝트 폴더를 CMake 프로젝트로 열 수도 있습니다. 빌드 후 리소스는 실행 파일 옆에 복사됩니다. Windows에서는 SFML DLL도 복사하며, SFML 패키지의 `bin` 폴더에 `openal32.dll`이 있으면 함께 복사합니다.

실행 파일은 기본적으로 실행 파일 옆의 `assets/`를 읽습니다. 다른 리소스 폴더를 사용하려면 첫 번째 인자로 경로를 전달하세요.

```sh
./build/Release/mugunghwa.exe ./assets
```

리소스를 읽지 못하면 실패한 파일 경로를 표준 오류에 출력하고 종료합니다.

## 프로젝트 구조

```text
assets/                   이미지, 오디오, 글꼴 및 글꼴 라이선스
include/Game.h            게임 상태와 리소스 선언
src/Game.cpp              게임 루프, 캐릭터, 술래와 화면 처리
src/main.cpp              진입점 및 리소스 경로 처리
tools/generate_audio.py   합성 오디오 생성 스크립트
CMakeLists.txt            빌드 설정
게임 실행.bat             Windows 실행 바로가기
```

## 리소스

- 이미지: 이 프로젝트를 위해 AI로 생성한 픽셀 아트입니다.
- 오디오: `python tools/generate_audio.py`로 생성한 합성음입니다. 술래 신호는 음성 대신 멜로디로 재생됩니다.
- 글꼴: [Press Start 2P](https://github.com/google/fonts/tree/main/ofl/pressstart2p). 라이선스 전문은 [`assets/OFL.txt`](assets/OFL.txt)에 있습니다.
