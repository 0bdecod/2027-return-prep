# November 2026 — C Programming Monthly Review

> 복학 준비 | 2026.11.04–11.29  
> 핵심 주제: 배열 · 포인터 · 문자열 · 입력 검증 · 기초 알고리즘 · 메모리 안전성

## 1. 학습 기록

| 날짜 | 학습 주제 | 핵심 코드 |
| --- | --- | --- |
| [11/04](11_04/README.md) | 최댓값, 조건문 | [max.c](11_04/max.c) |
| [11/07](11_07/README.md) | 주소, ASLR, 배열 경계 | [pointers_and_arrays.c](11_07/pointers_and_arrays.c) |
| [11/09](11_09/README.md) | 값 전달, 포인터, swap | [value_and_swap.c](11_09/value_and_swap.c) |
| [11/11](11_11/README.md) | 배열과 포인터, 합, sizeof | [array_pointers.c](11_11/array_pointers.c) |
| [11/13](11_13/README.md) | 문자열 함수, 이름 입력 및 비교 | [string_functions.c](11_13/string_functions.c), [read_name.c](11_13/read_name.c), [compare_names.c](11_13/compare_names.c) |
| [11/25](11_25/README.md) | 부분 배열과 함수 재사용 | [array.c](11_25/array.c) |
| [11/27](11_27/README.md) | fgets, 개행 제거, 경계값 | [remove_newline.c](11_27/remove_newline.c) |
| [11/29](11_29/README.md) | Week 1 복습, 좌표 알고리즘 | [array_review.c](11_29/array_review.c), [string_review.c](11_29/string_review.c) |

## 2. 최우선 복습 개념

### 2.1. 배열과 포인터는 같은 것이 아니다

```c
int arr[6] = {2, 4, 6, 8, 10, 12};
int *p = arr;
```

배열은 연속된 원소를 저장하는 객체이고 포인터는 주소를 저장하는 변수다. 대부분의 표현식에서 배열 이름은 첫 원소를 가리키는 포인터로 변환되지만, sizeof의 피연산자 등에서는 변환되지 않는다.

| 표현 | 의미 | 결과 또는 유효성 |
| --- | --- | --- |
| `arr + 2` | 세 번째 원소의 주소 | `&arr[2]` |
| `*(arr + 2)` | 세 번째 원소의 값 | 6 |
| `arr[2]` | 인덱스 접근 | 6 |
| `arr + 5` | 마지막 원소의 주소 | 유효 |
| `arr + 6` | 마지막 원소 바로 다음 위치 | 생성 가능 |
| `*(arr + 6)` | 범위 밖 역참조 | UB |
| `arr + 7` | 허용 범위를 벗어난 포인터 연산 | UB |

```text
index       0    1    2    3    4    5     6
          +----+----+----+----+----+----+
value     |  2 |  4 |  6 |  8 | 10 | 12 |  one-past
          +----+----+----+----+----+----+
           ^         ^                   ^
          arr      arr+2               arr+6
```

**주소 생성과 메모리 접근은 다르다.** one-past 포인터는 종료 경계로 사용할 수 있지만 읽거나 쓸 수 없다. 포인터 연산은 같은 배열의 범위와 one-past 위치 안에서 해야 한다.

```c
for (const int *q = arr; q != arr + 6; ++q) {
    printf("%d\n", *q);
}
```

### 2.2. NULL, 널 문자, 개행, EOF

| 표현 | 의미 | 용도 |
| --- | --- | --- |
| `NULL` | 널 포인터 상수를 나타내는 매크로 | 포인터 초기화 및 검사 |
| `'\0'` | 값이 0인 문자 상수 | C 문자열의 종료 |
| `'0'` | 숫자 0을 나타내는 문자 | 숫자 문자 변환 |
| `'\n'` | 개행 문자 | 줄바꿈 |
| `EOF` | 음수인 정수 상수 매크로 | 입력 함수의 종료/실패 신호 |

```c
char *p = NULL;
char str[8] = "ABCDE";
str[1] = '\0';
```

결과: strlen(str)은 1, str[3]은 'D', sizeof(str)은 8이다. 첫 널 문자 뒤의 데이터는 자동으로 삭제되지 않는다. NULL은 모든 잘못된 포인터를 검출하는 수단이 아니며, 널 포인터의 내부 표현이 반드시 모든 비트 0인 것도 아니다.

### 2.3. strlen과 sizeof

| 표현 | 결과 | 설명 |
| --- | --- | --- |
| `strlen("Hello")` | 5 | 첫 널 문자 이전 바이트 수 |
| `sizeof("Hello")` | 6 | 널 문자 포함 |
| `sizeof(arr)` | `6 * sizeof(int)` | 실제 배열의 전체 크기 |
| `sizeof(p)` | 환경 의존 | 포인터 자체의 크기 |
| `sizeof(arr) / sizeof(arr[0])` | 6 | 실제 배열이 보이는 범위에서 원소 개수 |

strlen은 유효하게 널 종료된 문자열에만 사용한다. UTF-8 문자열에서는 한글 글자 수와 바이트 수가 다를 수 있다. 함수의 배열형 매개변수는 포인터형으로 조정되므로 sizeof로 호출자의 배열 길이를 복원할 수 없다.

### 2.4. 값 전달, const, swap

C는 항상 값에 의한 전달이다. 주소를 전달할 때도 주소 값이 복사된다.

```c
void swap(int *a, int *b) {
    int temp = *a;
    *a = *b;
    *b = temp;
}
// swap(&x, &y);
```

두 포인터는 유효하고 쓰기 가능한 객체를 가리켜야 한다. `const int *p`는 p를 통한 원소 변경을 금지하지만 p 자체의 이동은 가능하다. `int *const p`는 반대로 포인터 자체의 재대입을 금지한다.

## 3. 재사용할 핵심 알고리즘과 구문

### 3.1. 최댓값/최솟값 갱신 — 11/04

```c
// 전제: n > 0, arr에 n개 원소 존재
int max = arr[0], min = arr[0];
for (size_t i = 1; i < n; ++i) {
    if (arr[i] > max) max = arr[i];
    if (arr[i] < min) min = arr[i];
}
```

O(n) 시간, O(1) 추가 공간. 초기값을 0으로 설정하면 모두 음수인 입력에서 최대값 계산이 틀릴 수 있다. 독립적으로 갱신해야 하는 조건은 무조건 else if로 묶지 않는다.

삼항 연산자: `max = (a > b) ? a : b;`

### 3.2. 부분 배열 합 — 11/11, 11/25, 11/29

```c
long long sum_array(const int *arr, size_t len) {
    long long sum = 0;
    for (size_t i = 0; i < len; ++i)
        sum += arr[i];
    return sum;
}
```

원본 코드를 개선해 길이는 size_t, 합은 long long으로 지정했다. 합이 long long 범위 안에 있다는 전제는 여전히 필요하다.

```c
int arr[] = {3, 6, 9, 12, 15};
size_t n = sizeof(arr) / sizeof(arr[0]);
size_t offset = 2, len = 3;
if (offset <= n && len <= n - offset) {
    printf("%lld\n", sum_array(arr + offset, len)); // 36
}
```

| 호출 | 결과 |
| --- | ---: |
| sum_array(arr, 5) | 45 |
| sum_array(arr + 2, 3) | 36 |
| sum_array(arr + 4, 1) | 15 |
| sum_array(arr + 5, 0) | 0 |
| sum_array(arr + 5, 1) | UB: 호출 금지 |

함수는 전달받은 위치를 자신의 인덱스 0으로 사용한다. offset을 먼저 확인하고 n-offset을 계산하면 unsigned underflow 및 offset+len 오버플로우 위험을 피할 수 있다. O(len) 시간, O(1) 추가 공간.

### 3.3. 안전한 문자열 입력과 개행 제거 — 11/13, 11/27, 11/29

```c
char name[8] = {0};
if (fgets(name, sizeof(name), stdin) == NULL) {
    return 1;
}

size_t before = strlen(name);
char *newline = strchr(name, '\n');
if (newline != NULL) {
    *newline = '\0';
}
size_t after = strlen(name);

printf("Length: %zu -> %zu\n", before, after);
printf("Buffer size: %zu\n", sizeof(name));
```

간결한 대안:

```c
name[strcspn(name, "\n")] = '\0';
```

strchr은 찾은 문자의 주소 또는 NULL을 반환한다. strcspn은 처음 만나는 개행의 인덱스를 반환하며 없으면 기존 널 문자의 인덱스를 반환한다.

| 입력 후 Enter | 제거 전 길이 | 제거 후 길이 | 남은 입력 |
| --- | ---: | ---: | --- |
| 빈 줄 | 1 | 0 | 없음 |
| A | 2 | 1 | 없음 |
| ABCDEF | 7 | 6 | 없음 |
| ABCDEFG | 7 | 7 | 개행 |
| ABCDEFGHIJ | 7 | 7 | HIJ + 개행 |

**fgets의 성공과 한 줄 전체를 읽었다는 사실은 다르다.** 개행이 없으면 버퍼가 가득 찼거나 개행 없이 EOF에 도달했을 수 있다. 다음 입력이 필요한 경우 나머지 줄을 처리한다. 아래는 개행이 없을 때 나머지를 버리는 정책의 보충 예제다(텍스트 입력 기준).

```c
if (newline == NULL) {
    int ch;
    while ((ch = getchar()) != '\n' && ch != EOF) {
        // 남은 입력 소비
    }
}
```

getchar의 반환값은 EOF와 구분하기 위해 int에 저장한다. 입력 오류를 따로 구분해야 하면 ferror(stdin), feof(stdin)을 확인한다.

### 3.4. 문자열 비교와 복사 — 11/13

```c
if (strcmp(a, b) == 0) {
    puts("Same");
}
```

strcmp는 같으면 0, 작으면 음수, 크면 양수다. 반환값이 반드시 -1 또는 1인 것은 아니다. 문자열 내용 비교에 ==를 사용하면 주소를 비교하게 된다.

```c
char src[] = "Hello";
char dest[10];
if (strlen(src) < sizeof(dest)) {
    strcpy(dest, src);
}
```

복사 시 널 문자까지 들어갈 공간이 필요하고 원본과 목적지 영역은 겹치면 안 된다. 위 코드는 원본이 유효한 문자열이고 목적지가 실제 배열인 경우다.

### 3.5. 좌표 알고리즘 — 11/29 README 기반 재구성

#### 경계까지의 최소 거리 (BOJ 1085 유형)

```c
int d = x;
if (y < d) d = y;
if (w - x < d) d = w - x;
if (h - y < d) d = h - y;
```

전제: 점이 (0,0)과 (w,h)로 둘러싸인 직사각형 내부 또는 경계에 있다. 네 방향 거리의 최소값이다.

#### 네 번째 꼭짓점 (BOJ 3009 유형)

```c
int x4 = x1 ^ x2 ^ x3;
int y4 = y1 ^ y2 ^ y3;
```

축에 평행한 직사각형에서 같은 좌표가 두 번 나타나는 특성을 이용한다. a ^ a = 0, a ^ 0 = a. 임의의 직사각형에는 적용할 수 없다.

#### 좌표의 범위로 넓이 계산 (BOJ 9063 유형)

```c
// n >= 1, 첫 좌표를 성공적으로 읽은 이후
int minX = x, maxX = x, minY = y, maxY = y;
// 나머지 좌표를 읽으면서 아래 갱신
if (x < minX) minX = x;
if (x > maxX) maxX = x;
if (y < minY) minY = y;
if (y > maxY) maxY = y;
// 모든 좌표 처리 후 (결과가 long long 범위 내라는 전제)
long long area = ((long long)maxX - minX)
               * ((long long)maxY - minY);
```

점이 2개라도 x와 y가 모두 다르면 넓이는 양수일 수 있다. n <= 2라는 이유로 넓이를 0으로 설정하지 않는다. O(n) 시간, O(1) 추가 공간.

## 4. 보충 알고리즘 — 11월 백준 질의 기반

이 절은 날짜별 저장소 C 소스에 없는 문제 풀이를 월간 복습용으로 별도 정리한 것이다. 아래 코드는 재사용 가능한 핵심 부분이며 모든 조각이 독립 실행 프로그램인 것은 아니다.

### 4.1. 문자열 뒤집기 (O(n))

```c
size_t len = strlen(s);
for (size_t i = 0; i < len / 2; ++i) {
    char temp = s[i];
    s[i] = s[len - 1 - i];
    s[len - 1 - i] = temp;
}
```

마지막 인덱스는 len-1이다. 전체를 순회하면 두 번 교환하여 원상 복구된다. 널 문자는 교환하지 않는다.

### 4.2. 진법 변환 (BOJ 2745, 11005)

B진법에서 10진법: 매 자리에서 기존 값에 B를 곱하고 현재 자릿값을 더한다. pow를 사용할 필요가 없다.

```c
long long total = 0;
for (size_t i = 0; s[i] != '\0'; ++i) {
    int v = (s[i] >= 'A' && s[i] <= 'Z')
          ? s[i] - 'A' + 10 : s[i] - '0';
    total = total * base + v;
}
```

전제: 일반적인 ASCII 호환 환경, 유효한 대문자/숫자 입력, 2 <= base <= 36, 모든 중간값이 long long 범위 내.

10진법에서 B진법: 나머지를 저장하고 몫으로 갱신한 뒤 뒤집는다.

```c
// n >= 0, n은 long long, 2 <= base <= 36
char s[sizeof(long long) * CHAR_BIT + 1]; // <limits.h>
size_t len = 0;
const char digits[] = "0123456789ABCDEFGHIJKLMNOPQRSTUVWXYZ";
do {
    s[len++] = digits[n % base];
    n /= base;
} while (n > 0);
s[len] = '\0';
// 4.1의 문자열 뒤집기 적용
```

나머지가 0이어도 변환은 계속되어야 한다. 종료 조건은 n > 0이며 strlen 사용 전 널 종료가 필수다.

### 4.3. 약수, 소수, 소인수분해 (BOJ 2501, 2581, 11653)

```c
int isPrime(int n) {
    if (n < 2) return 0;
    for (int i = 2; i <= n / i; ++i) {
        if (n % i == 0) return 0;
    }
    return 1;
}
```

O(sqrt(n)) 시간. i*i 대신 i <= n/i를 사용하면 곱셈 오버플로우를 피할 수 있다.

```c
// n >= 1, k >= 1
int count = 0, answer = 0;
for (long long i = 1; i <= n; ++i) {
    if (n % i == 0 && ++count == k) {
        answer = (int)i; // n이 int라는 전제
        break;
    }
}
```

K번째 약수를 찾는 순간 종료한다. 약수가 부족하면 초기값 0을 유지한다. n 자체도 약수다. 위 방식은 O(n)이며, 약수 쌍을 활용하면 O(sqrt(n)) 탐색으로 개선할 수 있다.

```c
// n >= 1
for (int i = 2; i <= n / i; ++i) {
    while (n % i == 0) {
        printf("%d\n", i);
        n /= i;
    }
}
if (n > 1) printf("%d\n", n);
```

소인수분해는 매번 isPrime을 호출할 필요가 없다. 작은 인수를 제거하고 남은 n > 1은 마지막 소인수다.

### 4.4. 반복 시뮬레이션을 수식으로 바꾸기 (BOJ 2869)

달팽이가 하루 A만큼 오르고 밤에 B만큼 내려가며 목표 높이가 V일 때, 마지막 날에는 미끄러지지 않는다.

```c
// 0 < B < A <= V, long long
long long remain = V - A;
long long step = A - B;
long long days = remain / step + (remain % step != 0) + 1;
```

O(1) 시간. 마지막 날을 제외한 이동 횟수를 올림한 후 1을 더한다. 반복문을 작성하기 전에 입력 최대 크기와 수학적 규칙을 확인한다.

### 4.5. 반복문 종료와 2차원 배열

```c
int a, b;
while (scanf("%d %d", &a, &b) == 2) {
    if (a == 0 && b == 0) break;
    // 정상적으로 읽은 두 정수 처리
}
```

scanf의 반환값은 성공적으로 대입한 항목 수다. != EOF만 검사하면 형식 불일치에서 반복이 멈추지 않을 수 있다. break는 가장 가까운 반복문 또는 switch만 종료하므로 중첩 반복문 전체를 종료하려면 플래그 또는 함수의 return을 활용한다.

색종이 유형(BOJ 2563): 좌표 (x,y)에 놓인 10x10 영역을 표시하는 핵심 패턴.

```c
int grid[100][100] = {0};
// 모든 색종이에 대해 반복; 0 <= x,y <= 90
for (int r = y; r < y + 10; ++r) {
    for (int c = x; c < x + 10; ++c) {
        grid[r][c] = 1;
    }
}
// 모든 색종이를 표시한 뒤 전체 격자를 순회하여 1의 개수를 센다.
```

반복문 변수의 초기화·조건·증감이 일치하는지 확인한다. 겹친 영역은 1로 표시하므로 중복 계산하지 않는다.

## 5. 코드 품질과 반복 실수 점검

| 실수 또는 위험 | 교정 원칙 |
| --- | --- |
| 배열 길이 n에 대해 i <= n 사용 | 원소 접근은 i < n |
| one-past 포인터를 역참조 | 경계 표시만 허용 |
| 문자열 초기화/널 종료 없이 strlen | 유효한 널 종료 보장 |
| fgets 반환값 확인 생략 | NULL 검사 후 문자열 사용 |
| 개행이 항상 읽힌다고 가정 | 버퍼 용량과 EOF 고려 |
| 배열 크기와 문자열 길이 혼동 | sizeof와 strlen 구분 |
| strcmp 결과가 정확히 1/-1이라고 가정 | 반환값의 부호만 사용 |
| 중첩 for문에서 다른 변수 증가 | 각 반복문의 제어 변수 확인 |
| int 범위, pow의 실수 연산 무시 | 입력 범위 확인 및 정수 연산 우선 |
| break가 바깥 반복문까지 종료한다고 가정 | 플래그 또는 return |
| 입력 개수만으로 잘못된 예외 처리 | 문제 정의와 반례 확인 |

### 실제 소스에서 발견한 개선 사항

- [11/29/string_review.c](11_29/string_review.c): `printf("Buffer size: %d\n", sizeof(name));`의 %d는 size_t와 맞지 않는다. **%zu**로 수정해야 한다. 기존 소스는 이번 작업에서 변경하지 않았다.
- [11/13/compare_names.c](11_13/compare_names.c): 두 fgets의 성공 여부를 검사하고, 필요하다면 개행 및 초과 입력을 처리한 뒤 비교한다.
- [11/25/array.c](11_25/array.c), [11/29/array_review.c](11_29/array_review.c): 합산 함수의 길이와 범위 계약을 명확하게 하고 합의 오버플로우를 고려한다.
- 인수가 없는 main 함수는 `int main(void)`로 명시하는 습관을 들인다.

### 유용한 검증 구문

```c
#include <assert.h>
// ...
assert(sum_array(arr, 5) == 45);
assert(sum_array(arr + 2, 3) == 36);
assert(sum_array(arr + 5, 0) == 0);
```

11/04와 11/09 예제처럼 정상값뿐 아니라 경계값·음수·동률·자기 자신과 swap을 검사한다. assert는 디버그용 계약 검사이며 NDEBUG 설정에서 제거될 수 있으므로 외부 입력 검증을 대체하지 않는다.

GCC/Clang 예시(지원 환경에서):

```sh
gcc -std=c17 -Wall -Wextra -Wpedantic -Wformat=2 -g -fsanitize=address,undefined example.c -o example
```

컴파일 성공이나 VS Code Problems 창에 오류가 없다는 사실만으로 런타임 안전성과 정답 여부가 보장되지는 않는다.

## 6. 보안 관점

| 개념 | 관련 실수 | 영향 |
| --- | --- | --- |
| Out-of-bounds Read | 배열 경계 밖 읽기 | 정보 노출, 충돌 가능 |
| Out-of-bounds Write | 배열 경계 밖 쓰기 | 메모리 손상 가능 |
| Buffer Overflow | 용량보다 많은 데이터 저장 | 메모리 손상, 보안 취약점 가능 |
| NULL Pointer Dereference | NULL 역참조 | 정의되지 않은 동작 |
| Signed Integer Overflow | 부호 있는 정수 표현 범위 초과 | 정의되지 않은 동작 |
| ASLR | 주소 배치 무작위화 | 일부 메모리 공격 완화 |

ASLR은 배열 범위 오류를 고치는 기능이 아니다. 실행 시 출력된 주소가 달라질 수 있지만 그것만으로 ASLR 적용 여부를 확정할 수 없다. 포인터 주소 출력은 `printf("%p", (void *)p);`, size_t 출력은 %zu를 사용한다.

## 7. 월간 복습 테스트

코드를 보지 않고 아래 내용을 설명하거나 구현한다.

- [ ] NULL, '\0', '0', '\n', EOF를 구분한다.
- [ ] arr+6 생성과 *(arr+6) 역참조의 차이를 설명한다.
- [ ] char str[8] = "ABCDE"; str[1] = '\0'; 이후 strlen, sizeof, str[3]을 예측한다.
- [ ] 배열과 포인터의 sizeof 차이 및 함수에서 길이를 별도로 받는 이유를 설명한다.
- [ ] swap과 const 포인터를 활용한 부분 배열 합을 구현한다.
- [ ] fgets 실패, 빈 줄, 최대 저장 길이, 초과 입력을 각각 처리한다.
- [ ] strchr 및 strcspn 개행 제거를 각각 구현한다.
- [ ] 최댓값/최솟값, 문자열 뒤집기, 진법 변환, 소수 판별을 구현한다.
- [ ] 소인수분해와 반복문 종료 조건을 설명한다.
- [ ] 좌표 XOR 및 범위 기반 넓이 계산의 적용 조건과 반례를 설명한다.

**핵심 확인 답:** 6개 배열의 arr+6은 유효한 one-past 포인터, 해당 위치의 역참조는 UB. 문자열 예제는 strlen 1, sizeof 8, str[3] 'D'.

## 8. 12월 학습 연결

1. 구조체 및 구조체 포인터: 여러 자료형을 하나의 객체로 묶고 -> 연산자 익히기.
2. 동적 메모리: malloc/calloc/realloc/free의 반환값, 수명, 소유권 관리.
3. 자료구조: 구조체와 포인터를 바탕으로 연결 리스트, 스택, 큐 구현.
4. 시스템 보안: 스택/힙, dangling pointer, use-after-free, 메모리 누수, Sanitizer 기반 오류 분석.

> 작성 범위: 11월 날짜별 README 8개와 C 소스 11개를 중심으로 정리했으며, 보충 알고리즘은 별도로 구분했다. 개선 코드는 리뷰용 재구성 예제이며 이번 작성 과정에서 컴파일·실행 검증하지 않았다.
