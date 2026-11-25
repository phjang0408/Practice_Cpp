// tetris.cpp
// 텍스트 콘솔 테트리스 (Windows / macOS / Linux 공용, C++17)
//
// 빌드
//   g++ / clang++ : g++ -std=c++17 -O2 tetris.cpp -o tetris
//   Visual Studio : 빈 콘솔 프로젝트에 이 파일 추가 후 실행 (C++17 이상)
//
// 조작
//   A / D 또는 방향키 좌우 : 이동
//   W 또는 방향키 위       : 회전
//   S 또는 방향키 아래     : 소프트 드롭
//   Space                  : 하드 드롭
//   P : 일시정지 / R : 재시작(게임오버 시) / Q : 종료

#include <algorithm>
#include <array>
#include <cctype>
#include <chrono>
#include <iostream>
#include <random>
#include <string>
#include <thread>
#include <vector>

#ifdef _WIN32
#define NOMINMAX
#include <conio.h>
#include <windows.h>
#ifndef ENABLE_VIRTUAL_TERMINAL_PROCESSING
#define ENABLE_VIRTUAL_TERMINAL_PROCESSING 0x0004
#endif
#else
#include <termios.h>
#include <unistd.h>
#endif

namespace {

    constexpr int kWidth = 10;
    constexpr int kHeight = 20;

    // ---------------- 블록 데이터 ----------------
    // 4x4 격자, 'X' = 채워진 칸. 순서: I, O, T, S, Z, J, L
    const std::array<const char*, 7> kShapes = {
        "...." "XXXX" "...." "....",  // I
        "...." ".XX." ".XX." "....",  // O
        "...." ".X.." "XXX." "....",  // T
        "...." ".XX." "XX.." "....",  // S
        "...." "XX.." ".XX." "....",  // Z
        "...." "X..." "XXX." "....",  // J
        "...." "..X." "XXX." "....",  // L
    };

    // 블록별 ANSI 글자색 (청록, 노랑, 보라, 초록, 빨강, 파랑, 흰색)
    const std::array<int, 7> kColors = { 36, 33, 35, 32, 31, 34, 37 };

    // 회전 상태 r에서 (x, y) 칸이 원본 모양의 몇 번째 문자인지 계산 (시계 방향 회전)
    int rotatedIndex(int x, int y, int r) {
        switch (r & 3) {
        case 0:  return y * 4 + x;
        case 1:  return 12 + y - x * 4;
        case 2:  return 15 - y * 4 - x;
        default: return 3 - y + x * 4;
        }
    }

    struct Piece {
        int type = 0;  // 0~6
        int rot = 0;  // 0~3
        int x = 0;  // 보드 기준 4x4 격자의 왼쪽 위 좌표
        int y = 0;
    };

    bool cellAt(const Piece& p, int cx, int cy) {
        return kShapes[p.type][rotatedIndex(cx, cy, p.rot)] == 'X';
    }

    // ---------------- 입력 ----------------
    enum class Key { None, Left, Right, Down, Rotate, Drop, Pause, Quit, Restart };

    Key mapChar(int c) {
        switch (std::tolower(c)) {
        case 'a': return Key::Left;
        case 'd': return Key::Right;
        case 's': return Key::Down;
        case 'w': return Key::Rotate;
        case ' ': return Key::Drop;
        case 'p': return Key::Pause;
        case 'q': return Key::Quit;
        case 'r': return Key::Restart;
        default:  return Key::None;
        }
    }

#ifdef _WIN32
    Key readKey() {
        if (!_kbhit()) return Key::None;
        int c = _getch();
        if (c == 0 || c == 224) {  // 방향키는 2바이트로 들어옴
            switch (_getch()) {
            case 72: return Key::Rotate;
            case 75: return Key::Left;
            case 77: return Key::Right;
            case 80: return Key::Down;
            default: return Key::None;
            }
        }
        return mapChar(c);
    }
#else
    int getByte() {
        unsigned char c;
        return read(STDIN_FILENO, &c, 1) == 1 ? c : -1;
    }

    Key readKey() {
        int c = getByte();
        if (c < 0) return Key::None;
        if (c == 27) {  // 방향키: ESC [ A/B/C/D
            int a = getByte();
            int b = getByte();
            if (a == '[') {
                switch (b) {
                case 'A': return Key::Rotate;
                case 'B': return Key::Down;
                case 'C': return Key::Right;
                case 'D': return Key::Left;
                default:  break;
                }
            }
            return Key::None;
        }
        return mapChar(c);
    }
#endif

    // 콘솔 설정과 복원을 담당 (RAII)
    class Console {
    public:
        Console() {
#ifdef _WIN32
            HANDLE h = GetStdHandle(STD_OUTPUT_HANDLE);
            DWORD mode = 0;
            GetConsoleMode(h, &mode);
            SetConsoleMode(h, mode | ENABLE_VIRTUAL_TERMINAL_PROCESSING);
#else
            tcgetattr(STDIN_FILENO, &old_);
            termios raw = old_;
            raw.c_lflag &= ~(ICANON | ECHO);  // 엔터 없이 즉시 입력, 화면에 안 찍히게
            raw.c_cc[VMIN] = 0;              // 입력 없으면 바로 반환 (논블로킹)
            raw.c_cc[VTIME] = 0;
            tcsetattr(STDIN_FILENO, TCSANOW, &raw);
#endif
            std::cout << "\x1b[2J\x1b[?25l";  // 화면 지우기 + 커서 숨김
        }
        ~Console() {
#ifndef _WIN32
            tcsetattr(STDIN_FILENO, TCSANOW, &old_);
#endif
            std::cout << "\x1b[0m\x1b[?25h\n";  // 색상 초기화 + 커서 표시
        }

    private:
#ifndef _WIN32
        termios old_{};
#endif
    };

    // ---------------- 게임 ----------------
    class Tetris {
    public:
        Tetris() : rng_(std::random_device{}()) { reset(); }

        bool finished() const { return quit_; }
        bool running()  const { return !paused_ && !over_; }

        int intervalMs() const { return std::max(100, 800 - (level_ - 1) * 70); }

        void handle(Key k) {
            if (k == Key::Quit) { quit_ = true; return; }
            if (k == Key::Restart && over_) { reset(); return; }
            if (k == Key::Pause && !over_) { paused_ = !paused_; return; }
            if (!running()) return;

            switch (k) {
            case Key::Left:   move(-1, 0); break;
            case Key::Right:  move(1, 0);  break;
            case Key::Rotate: rotate();    break;
            case Key::Down:   softDrop();  break;
            case Key::Drop:   hardDrop();  break;
            default: break;
            }
        }

        // 중력에 의해 한 칸 내려감
        void tick() {
            if (!move(0, 1)) lock();
        }

        std::string render() const {
            // 0 = 빈칸, 1~7 = 블록, 8 = 고스트(착지 예상 위치)
            auto view = board_;
            forEachCell(ghost(), [&](int x, int y) {
                if (y >= 0 && view[y][x] == 0) view[y][x] = 8;
                });
            forEachCell(cur_, [&](int x, int y) {
                if (y >= 0) view[y][x] = cur_.type + 1;
                });

            std::string out = "\x1b[H";  // 커서를 맨 위로 (깜빡임 방지)
            for (int y = 0; y < kHeight; ++y) {
                out += "  |";
                for (int x = 0; x < kWidth; ++x) out += cellText(view[y][x]);
                out += "|   " + sideText(y) + "\x1b[K\n";
            }
            out += "  +" + std::string(kWidth * 2, '-') + "+\x1b[K\n";
            return out;
        }

    private:
        using Board = std::array<std::array<int, kWidth>, kHeight>;

        Board board_{};
        Piece cur_{};
        int next_ = 0;
        std::vector<int> bag_;
        std::mt19937 rng_;

        int score_ = 0, lines_ = 0, level_ = 1;
        bool over_ = false, paused_ = false, quit_ = false;

        void reset() {
            for (auto& row : board_) row.fill(0);
            bag_.clear();
            score_ = lines_ = 0;
            level_ = 1;
            over_ = paused_ = false;
            next_ = randomType();
            spawn();
        }

        // 7-bag 방식: 7종을 섞어서 하나씩 꺼냄 (같은 블록 연속 편중 방지)
        int randomType() {
            if (bag_.empty()) {
                bag_ = { 0, 1, 2, 3, 4, 5, 6 };
                std::shuffle(bag_.begin(), bag_.end(), rng_);
            }
            int t = bag_.back();
            bag_.pop_back();
            return t;
        }

        template <class F>
        static void forEachCell(const Piece& p, F f) {
            for (int cy = 0; cy < 4; ++cy)
                for (int cx = 0; cx < 4; ++cx)
                    if (cellAt(p, cx, cy)) f(p.x + cx, p.y + cy);
        }

        // 벽/바닥/다른 블록과 겹치지 않는지 검사 (보드 위쪽 밖은 허용)
        bool fits(const Piece& p) const {
            for (int cy = 0; cy < 4; ++cy) {
                for (int cx = 0; cx < 4; ++cx) {
                    if (!cellAt(p, cx, cy)) continue;
                    int bx = p.x + cx, by = p.y + cy;
                    if (bx < 0 || bx >= kWidth || by >= kHeight) return false;
                    if (by >= 0 && board_[by][bx] != 0) return false;
                }
            }
            return true;
        }

        void spawn() {
            cur_ = Piece{ next_, 0, 3, -1 };
            next_ = randomType();
            if (!fits(cur_)) over_ = true;
        }

        bool move(int dx, int dy) {
            Piece t = cur_;
            t.x += dx;
            t.y += dy;
            if (!fits(t)) return false;
            cur_ = t;
            return true;
        }

        // 회전 후 벽에 막히면 좌우로 살짝 밀어서 재시도 (간단한 월킥)
        void rotate() {
            Piece t = cur_;
            t.rot = (t.rot + 1) & 3;
            for (int dx : {0, -1, 1, -2, 2}) {
                t.x = cur_.x + dx;
                if (fits(t)) { cur_ = t; return; }
            }
        }

        void softDrop() {
            if (move(0, 1)) score_ += 1;
            else lock();
        }

        void hardDrop() {
            int n = 0;
            while (move(0, 1)) ++n;
            score_ += n * 2;
            lock();
        }

        Piece ghost() const {
            Piece g = cur_;
            while (true) {
                Piece t = g;
                ++t.y;
                if (!fits(t)) return g;
                g = t;
            }
        }

        // 현재 블록을 보드에 고정
        void lock() {
            bool outOfTop = false;
            forEachCell(cur_, [&](int x, int y) {
                if (y < 0) outOfTop = true;
                else board_[y][x] = cur_.type + 1;
                });
            if (outOfTop) { over_ = true; return; }

            clearLines();
            spawn();
        }

        void clearLines() {
            int cleared = 0;
            for (int y = kHeight - 1; y >= 0;) {
                bool full = std::all_of(board_[y].begin(), board_[y].end(),
                    [](int c) { return c != 0; });
                if (!full) { --y; continue; }

                for (int yy = y; yy > 0; --yy) board_[yy] = board_[yy - 1];
                board_[0].fill(0);
                ++cleared;  // 같은 y를 다시 검사 (위 줄이 내려왔으므로)
            }

            static const int kLineScore[5] = { 0, 100, 300, 500, 800 };
            score_ += kLineScore[cleared] * level_;
            lines_ += cleared;
            level_ = lines_ / 10 + 1;
        }

        static std::string cellText(int v) {
            if (v == 0) return " .";
            if (v == 8) return "\x1b[90m::\x1b[0m";
            return "\x1b[" + std::to_string(kColors[v - 1]) + "m[]\x1b[0m";
        }

        std::string sideText(int y) const {
            switch (y) {
            case 0:  return "NEXT";
            case 1: case 2: case 3: case 4: {
                std::string s;
                Piece p{ next_, 0, 0, 0 };
                for (int cx = 0; cx < 4; ++cx)
                    s += cellAt(p, cx, y - 1) ? cellText(next_ + 1) : "  ";
                return s;
            }
            case 6:  return "SCORE  " + std::to_string(score_);
            case 7:  return "LINES  " + std::to_string(lines_);
            case 8:  return "LEVEL  " + std::to_string(level_);
            case 10: return "A D / <- ->  move";
            case 11: return "W   / Up     rotate";
            case 12: return "S   / Down   soft drop";
            case 13: return "Space        hard drop";
            case 14: return "P pause   Q quit";
            case 16:
                if (over_)   return "\x1b[31m*** GAME OVER ***\x1b[0m";
                if (paused_) return "\x1b[33m*** PAUSED ***\x1b[0m";
                return "";
            case 17: return over_ ? "R restart   Q quit" : "";
            default: return "";
            }
        }
    };

}  // namespace

int main() {
    using Clock = std::chrono::steady_clock;

    Console console;
    Tetris game;

    auto lastDrop = Clock::now();
    bool dirty = true;  // 화면이 바뀌었을 때만 다시 그림

    while (!game.finished()) {
        for (Key k; (k = readKey()) != Key::None;) {
            game.handle(k);
            dirty = true;
        }

        auto now = Clock::now();
        if (!game.running()) {
            lastDrop = now;  // 일시정지 중에는 낙하 타이머 정지
        }
        else if (now - lastDrop >= std::chrono::milliseconds(game.intervalMs())) {
            game.tick();
            lastDrop = now;
            dirty = true;
        }

        if (dirty) {
            std::cout << game.render() << std::flush;
            dirty = false;
        }
        std::this_thread::sleep_for(std::chrono::milliseconds(16));
    }
    return 0;
}