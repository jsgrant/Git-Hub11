# Git Hub11

C++17 + Qt6 Widgets + FFmpeg 기반 데스크톱 애플리케이션의 기본 골격입니다.
현재는 창 하나를 띄우고, 상태 표시줄에 연결된 FFmpeg 라이브러리 버전을 보여 주며,
**File > Open...** 으로 고른 미디어 파일의 포맷·길이·스트림 정보를 표시합니다.

## 디렉터리 구조

```
.
├── CMakeLists.txt          # Qt6 Widgets + FFmpeg(pkg-config) 빌드 구성
├── src/
│   ├── main.cpp            # 진입점
│   ├── MainWindow.h
│   └── MainWindow.cpp      # 메인 창, FFmpeg로 파일 정보 읽기
└── .github/workflows/
    └── build.yml           # Ubuntu CI 빌드
```

## 요구 사항

| 항목 | 버전 |
| --- | --- |
| CMake | 3.16 이상 |
| C++ 컴파일러 | C++17 지원 (GCC 9+, Clang 10+, MSVC 2019+) |
| Qt | 6.x (Widgets) |
| FFmpeg | libavformat, libavcodec, libavutil, libswscale 개발 패키지 + pkg-config |

## 빌드

### Ubuntu / Debian

```bash
sudo apt-get install -y build-essential cmake ninja-build pkg-config \
    qt6-base-dev libgl1-mesa-dev \
    libavformat-dev libavcodec-dev libavutil-dev libswscale-dev

cmake -S . -B build -G Ninja -DCMAKE_BUILD_TYPE=Release
cmake --build build
./build/GitHub11
```

### macOS (Homebrew)

```bash
brew install cmake ninja pkg-config qt ffmpeg

cmake -S . -B build -G Ninja -DCMAKE_PREFIX_PATH="$(brew --prefix qt)"
cmake --build build
open build/GitHub11.app
```

### Windows (vcpkg)

```powershell
vcpkg install qtbase ffmpeg[avformat,avcodec,swscale] pkgconf --triplet x64-windows

cmake -S . -B build -DCMAKE_TOOLCHAIN_FILE="$env:VCPKG_ROOT/scripts/buildsystems/vcpkg.cmake"
cmake --build build --config Release
```

Qt를 공식 설치 프로그램으로 설치했다면 `-DCMAKE_PREFIX_PATH=C:/Qt/6.x.x/msvc2019_64` 처럼
Qt 경로를 지정하세요. FFmpeg는 `pkg-config`가 `.pc` 파일을 찾을 수 있어야 합니다
(`PKG_CONFIG_PATH` 환경 변수로 경로 지정 가능).

## CI

`main` 브랜치 push와 모든 PR에서 GitHub Actions가 Ubuntu 24.04에서 빌드하고,
오프스크린 모드로 앱을 잠깐 실행해 정상 기동을 확인합니다.
