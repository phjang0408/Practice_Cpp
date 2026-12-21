# 선행: C++ 자료구조 복습 (코테용)

## 목표
자료구조 **개념은 이미 앎** → 문법 재학습이 아니라 **코테에서 C++ STL로 쓰는 법**을 손에 익히기.
(STL 기본 문법은 `01_DOIT/CHAPTER12`, `CHAPTER12_2`, `CHAPTER12_3_Algorithm`에서 학습함 — 막히면 거기 참고)

## 진행 방식: 문제 먼저 → 정리는 나중에
1. **문제부터 풀기**: 단계별 권장 문제 2~3개를 `NN_주제/BJ_번호.cpp`로 풀기. 막히면 `01_DOIT` 파일이나 cppreference 참고
2. **풀고 나서 짧게 기록**: 풀이 파일 맨 위에 주석 2~3줄
   ```cpp
   // 자료구조: 왜 이걸 골랐는지
   // 처음에 틀린 이유 / 새로 알게 된 것
   ```
3. **단계 마무리**: 그 단계에서 **새로 알게 된 것만** `NN_주제.cpp`에 모으기 (사용법 + 시간복잡도 주석)

- 파일은 **실제로 작성할 때 만들기** (빈 템플릿을 미리 만들어 두지 않음 → 진행 상황이 헷갈리지 않게)

### 풀이 기본 틀 · 맥 환경 주의
```cpp
#include <iostream>   // 맥(clang)은 <bits/stdc++.h> 없음 → 헤더 직접 포함
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(NULL);
    // 출력은 endl 대신 '\n' (힙 문제 등 출력 많으면 시간초과 원인)
    return 0;
}
```
- 예제 입력은 Code Runner 터미널에 붙여넣기. 길면 `./BJ_번호 < input.txt`

## 폴더 구성
```
00_자료구조_복습/
├── README.md               ← 이 파일 (순서 + 체크리스트)
├── 01_vector_pair_정렬/    ← ① 문제 풀이 BJ_xxxx.cpp
├── 01_vector_pair_정렬.cpp ← ② 단계 마무리 정리
├── 02_string.cpp
├── 02_string/
├── 03_stack.cpp
├── 03_stack/
├── 04_queue_deque.cpp
├── 04_queue_deque/
├── 05_priority_queue.cpp
├── 05_priority_queue/
├── 06_set_map.cpp
├── 06_set_map/
├── 07_unordered_map_set.cpp
├── 07_unordered_map_set/
└── 08_복습_혼합문제/        ← 어떤 자료구조를 쓸지 스스로 고르는 연습
```

---

## 학습 순서

### 01. vector · pair · 정렬
모든 자료구조·알고리즘의 바탕이라 가장 먼저.
- 크기 지정 초기화 `vector<int> v(n, 0)`, 2차원 `vector<vector<int>> g(n, vector<int>(m))`
- `pair`, `tuple` 정렬 기본 규칙 (first → second 순)
- `sort` + 비교 함수(람다), 내림차순 `greater<>()`
- 정렬 + `unique` + `erase`로 중복 제거
- `fill`, `memset`(0, -1만 안전), `accumulate`, `max_element`
- 권장: 11650 좌표 정렬하기, 1181 단어 정렬, 10814 나이순 정렬

### 02. string
코테 문제의 상당수가 문자열 입력을 다룸.
- `getline`과 `cin` 섞어 쓸 때 주의점
- `substr`, `find`(+ `string::npos`), `reverse`, `to_string`, `stoi`
- 문자 ↔ 숫자 변환 (`c - '0'`, `c - 'a'`), 알파벳 개수 세기 배열 `cnt[26]`
- 권장: 10809 알파벳 찾기, 1157 단어 공부, 1316 그룹 단어 체커
- ✅ 푼 문제: 10809 알파벳 찾기, 15829 Hashing (서브: 모듈러 연산), 1157 단어 공부, 1316 그룹 단어 체커

### 03. stack
- `push / pop / top / empty`, **`empty()` 확인 없이 `top()` 호출 금지**
- 활용 패턴: 괄호 짝 맞추기, 가장 최근 것과 비교하기
- ✅ 이미 푼 문제: 10773 제로
- 권장: 9012 괄호, 1874 스택 수열, 4949 균형잡힌 세상
- ✅ 푼 문제: 9012 괄호, 4949 균형잡힌 세상, 1874 스택 수열

### 04. queue · deque
섹션 3의 BFS 직전 준비.
- `queue`: `push / pop / front / back`
- `deque`: 양쪽 삽입·삭제, 인덱스 접근 가능
- 활용 패턴: 순서대로 처리하는 시뮬레이션, 회전
- ✅ 이미 푼 문제: 1966 프린터 큐
- 권장: 2164 카드2, 10866 덱, 1021 회전하는 큐
- ✅ 푼 문제: 2164 카드2, 10866 덱, 1021 회전하는 큐

### 05. priority_queue (DOIT에서 다루지 않은 부분)
섹션 6(그리디), 섹션 9(다익스트라)에서 핵심.
- 기본은 **최대 힙** / 최소 힙은 `priority_queue<int, vector<int>, greater<int>>`
- `pair`를 넣으면 first 기준 → 다익스트라에서 `{-거리, 정점}` 트릭
- 비교 구조체(`struct cmp`)로 직접 우선순위 정하기
- 권장: 11279 최대 힙, 1927 최소 힙, 11286 절댓값 힙
- ✅ 푼 문제: 11279 최대 힙, 1927 최소 힙, 11286 절댓값 힙

### 06. set · map (정렬된 연관 컨테이너)
- 삽입·탐색·삭제 모두 O(log N), **항상 정렬 상태 유지**
- `map[key]++`로 개수 세기 (없는 키에 접근하면 자동 생성됨 주의)
- `count`, `find`, `lower_bound` / `upper_bound`
- `multiset`: 중복 허용 + 최솟값·최댓값 동시 관리
- 권장: 1620 나는야 포켓몬 마스터 이다솜, 7785 회사에 있는 사람, 7662 이중 우선순위 큐

### 07. unordered_map · unordered_set (처음 써 보는 부분)
- 평균 O(1), 정렬 안 됨 → **순서가 필요 없을 때만** map 대신 사용
- map과 시간 차이 직접 비교해 보기
- 권장: 1764 듣보잡, 10816 숫자 카드 2 (map으로도 풀어 보고 비교)

### 08. 복습 · 혼합 문제
문제만 보고 **어떤 자료구조를 쓸지 고르는** 연습.
- 권장: 1406 에디터 (stack 2개 또는 list), 5397 키로거, 2346 풍선 터뜨리기

---

## 체크리스트
- [x] 01. vector · pair · 정렬 (11650, 11651, 1181, 10814)
- [x] 02. string (10809, 1157, 1316 + 서브 15829)
- [x] 03. stack (9012, 4949, 1874)
- [x] 04. queue · deque (2164, 10866, 1021)
- [x] 05. priority_queue (11279, 1927, 11286)
- [ ] 06. set · map
- [ ] 07. unordered_map · unordered_set
- [ ] 08. 복습 · 혼합 문제

다 끝나면 `../로드맵.md`의 "선행: C++ 자료구조 복습"에 체크 → 섹션 1 시작.
