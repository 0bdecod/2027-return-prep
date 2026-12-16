# 2026.12.16 - EOF and File Status

## 1. 학습 목표

- EOF의 정확한 의미 이해
- `fgets()`의 반환값과 파일 스트림 상태의 관계 이해
- `feof()`와 `ferror()`의 차이
- 정상적인 EOF와 파일 읽기 오류 구분
- 빈 파일과 빈 줄의 차이 이해
- 파일 열기 실패와 파일 읽기 실패 구분
- 데이터 파싱 실패와 유효성 검사 실패 구분
- 실행 결과 예측 및 실제 실행 결과 비교
- C언어 기술 문서에 사용되는 영어 표현 학습
- 파일 및 로그 분석 프로그램의 신뢰성 확보

## 2. 핵심 개념

### 2.1. File Input

C언어에서는 파일 스트림을 통해 데이터를 읽고, 각 입출력 함수의 반환값과 스트림의 상태 정보를 이용하여 처리 결과를 판단할 수 있다.

| 함수 | 반환 자료형 | 주요 역할 |
|---|---|---|
| `fopen()` | FILE * | 파일 스트림 열기 |
| `fgets()` | char * | 스트림에서 문자열 읽기 |
| `feof()` | int | EOF 상태 확인 |
| `ferror()` | int | 읽기 및 쓰기 오류 상태 확인 |
| `clearerr()` | void | EOF 및 오류 표시 초기화 |
| `fclose()` | int | 파일 스트림 닫기 |

위 함수들은 `<stdio.h>` 헤더에서 제공한다.

### 2.2. fgets의 반환값

```c
char *fgets(char *str, int n, FILE *stream);
```

`fgets()`는 지정된 스트림에서 최대 n-1개의 문자를 읽어 대상 배열에 저장한다.

| 상황 | 반환값 |
|---|---|
| 문자열 읽기 성공 | 대상 배열의 시작 주소 |
| 빈 줄 읽기 성공 | 대상 배열의 시작 주소 |
| 아무 문자도 읽지 못하고 EOF 도달 | NULL |
| 파일 읽기 오류 발생 | NULL |

반환값이 NULL이라는 사실만으로 정상적인 EOF인지 파일 읽기 오류인지 판단할 수 없다.

이를 구분하기 위해 `feof()`와 `ferror()`를 사용한다.

### 2.3. EOF (End Of File)

EOF는 파일 또는 입력 스트림의 끝을 나타내는 음수 정수 상수이다.

일반적인 구현에서는 -1로 정의되지만, C 표준에서 반드시 -1이어야 한다고 규정하지는 않는다.

EOF에 대한 주요 특징은 다음과 같다.

- 일반적인 파일 끝에 저장된 실제 문자가 아니다.
- 파일 입력 함수에서 더 이상 읽을 데이터가 없는 상황을 나타낼 수 있다.
- 일부 입출력 함수에서는 오류 발생 시에도 EOF를 반환한다.
- `fgets()`는 EOF 자체가 아닌 NULL을 반환한다.
- 파일의 마지막 데이터를 성공적으로 읽었다고 해서 반드시 즉시 EOF 상태가 설정되는 것은 아니다.

### 2.4. feof

`feof()`는 파일 스트림의 EOF 표시 상태를 확인하는 함수이다.

```c
int feof(FILE *stream);
```

| 반환값 | 의미 |
|---|---|
| 0 | EOF 표시가 설정되지 않음 |
| 0이 아닌 값 | EOF 표시가 설정됨 |

`feof()`는 다음에 읽을 데이터가 있는지 미리 예측하는 함수가 아니다.

읽기 과정에서 파일의 끝에 도달하여 EOF 표시가 설정되었는지를 확인한다.

예를 들어 `Kim 80\n`이라는 한 줄만 존재하는 파일을 읽는 상황을 가정한다.

| 실행 단계 | fgets 반환값 | EOF 상태 |
|---|---|---|
| 파일 열기 직후 | 호출 전 | 0 |
| 첫 번째 줄 읽기 | 유효한 포인터 | 0 |
| 다음 읽기 시도 | NULL | 0이 아닌 값 |

마지막 줄에 개행 문자가 없는 경우에는 마지막 문자열을 성공적으로 읽는 과정에서 EOF 표시가 설정될 수도 있다.

### 2.5. ferror

`ferror()`는 파일 스트림의 오류 표시 상태를 확인하는 함수이다.

```c
int ferror(FILE *stream);
```

| 반환값 | 의미 |
|---|---|
| 0 | 오류 표시가 설정되지 않음 |
| 0이 아닌 값 | 오류 표시가 설정됨 |

파일 읽기 과정에서 입출력 오류가 발생하면 `ferror()`를 통해 해당 상태를 확인할 수 있다.

발생 가능한 오류의 예시는 다음과 같다.

- 저장 장치의 입출력 오류
- 파일 시스템 오류
- 네트워크 파일 시스템의 연결 문제
- 장치 또는 운영체제 수준의 읽기 오류

`ferror()`는 학생 점수가 잘못되었거나 문자열을 정수로 변환하지 못한 상황을 검사하는 함수가 아니다.

### 2.6. feof와 ferror의 차이

| 구분 | feof() | ferror() |
|---|---|---|
| 검사 대상 | EOF 표시 | 오류 표시 |
| 정상적인 파일 읽기 종료 | 설정될 수 있음 | 설정되지 않음 |
| 파일 읽기 오류 | 반드시 설정되는 것은 아님 | 설정됨 |
| 문자열 파싱 실패 검사 | 불가능 | 불가능 |
| 데이터 유효성 검사 | 불가능 | 불가능 |
| 상태 초기화 | clearerr | clearerr |

두 상태는 반드시 상호 배타적인 것은 아니므로 오류 상태를 우선적으로 확인하는 것이 적절하다.

```c
if (ferror(fp)) {
    printf("Read error\n");
} else if (feof(fp)) {
    printf("Normal EOF\n");
}
```

### 2.7. 올바른 파일 읽기 반복문

**권장하지 않는 방식**

```c
while (!feof(fp)) {
    fgets(line, sizeof(line), fp);

    /* 데이터 처리 */
}
```

위 방식은 마지막 읽기 시도가 실패한 이후에도 반복문 내부의 데이터 처리 코드가 실행될 수 있다는 문제가 있다.

읽기 결과를 검사하지 않으면 이전에 저장된 문자열을 다시 처리하거나 유효하지 않은 버퍼를 사용할 가능성이 있다.

**권장 방식**

```c
while (fgets(line, sizeof(line), fp) != NULL) {
    /* 읽기에 성공한 데이터 처리 */
}

if (ferror(fp)) {
    printf("Read error\n");
} else if (feof(fp)) {
    printf("Normal EOF\n");
}
```

파일의 상태를 먼저 추측하는 것이 아니라 실제 읽기 결과를 검사한 이후 데이터를 처리한다.

### 2.8. clearerr

`clearerr()`는 파일 스트림의 EOF 표시와 오류 표시를 초기화하는 함수이다.

```c
clearerr(fp);
```

단, 표시 상태를 초기화한다고 해서 실제 입출력 오류의 원인이 해결되거나 파일의 읽기 위치가 처음으로 이동하는 것은 아니다.

파일을 다시 처음부터 읽으려면 파일 위치를 변경하는 별도의 작업이 필요하다.

## 3. File Status

### 3.1. 정상적인 EOF

정상적인 EOF는 파일을 성공적으로 열고 읽는 과정에서 더 이상 읽을 데이터가 존재하지 않는 상태이다.

```text
Open file
    ↓
Read data
    ↓
Process data
    ↓
No more data
    ↓
Normal EOF
```

파일의 끝에 도달하는 것은 일반적인 파일 처리 과정에서 예상되는 정상적인 종료 조건이다.

### 3.2. 빈 파일

빈 파일(Empty File)은 데이터가 전혀 존재하지 않는 파일이다.

```text
File size: 0 bytes
```

파일 자체는 존재하므로 `fopen()`은 성공할 수 있다.

그러나 첫 번째 `fgets()` 호출에서 읽을 문자가 없으므로 NULL을 반환하고 EOF 상태가 설정된다.

| 항목 | 결과 |
|---|---|
| fopen | 성공 |
| fgets | NULL |
| 반복문 실행 횟수 | 0 |
| 유효 데이터 | 0 |
| 잘못된 데이터 | 0 |
| EOF | 설정 |
| Error | 미설정 |

빈 파일은 그 자체로 파일 읽기 오류를 의미하지 않는다.

### 3.3. 빈 줄

빈 줄(Blank Line)은 일반적으로 개행 문자만 존재하는 줄을 의미한다.

```text
File contents: "\n"
```

빈 파일과 달리 실제로 읽을 데이터가 존재한다.

```text
Index     0      1
       +------+------+
Value  | 0x0A | 0x00 |
       +------+------+
Char      \n     \0
```

ASCII 호환 환경에서 `fgets()`로 빈 줄을 읽으면 개행 문자와 문자열 종료 문자가 배열에 저장된다.

따라서 읽기는 성공하지만 이름과 점수를 추출하는 과정에서는 파싱 실패가 발생한다.

이번 실습의 정책에서는 빈 줄을 하나의 잘못된 데이터로 집계한다.

### 3.4. 빈 파일과 빈 줄 비교

| 항목 | Empty File | Blank Line |
|---|---|---|
| 파일 존재 여부 | O | O |
| 파일 내용 | 없음 | 개행 문자 존재 |
| 예시 파일 크기 | 0B | 1B, LF 기준 |
| fopen 성공 여부 | 성공 | 성공 |
| 첫 번째 fgets | NULL | 유효한 포인터 |
| 반복문 실행 횟수 | 0 | 1 |
| 유효 데이터 | 0 | 0 |
| 잘못된 데이터 | 0 | 1 |
| 최종 EOF | 설정 | 설정 |

Windows의 CRLF 개행을 사용하는 파일은 빈 줄 하나가 2 bytes로 저장될 수 있다.

빈 파일과 빈 줄이 동일하게 유효 데이터 0개를 반환하더라도 내부 처리 과정은 서로 다르다.

### 3.5. 파일 열기 실패

파일이 존재하지 않거나 접근 권한 등의 문제가 발생하면 `fopen()`은 NULL을 반환한다.

```c
FILE *fp = fopen("missing.txt", "r");

if (fp == NULL) {
    perror("fopen");
    return 1;
}
```

파일 열기에 실패하면 유효한 파일 스트림 자체가 확보되지 않은 상태이다.

따라서 해당 포인터를 `fgets()`, `feof()`, `ferror()`, `fclose()` 등의 함수에 전달해서는 안 된다.

파일 열기 실패는 정상적인 EOF와 구분해야 한다.

### 3.6. 파일 읽기 오류

파일 열기에 성공하였더라도 이후 읽기 과정에서 오류가 발생할 수 있다.

```text
fopen 성공
    ↓
fgets 실행
    ↓
읽기 오류 발생
    ↓
NULL 반환
    ↓
ferror 검사
    ↓
Read Error
```

읽기 오류가 발생하기 전에 일부 데이터가 정상적으로 처리되었을 수도 있다.

이 경우 기존 집계 결과는 전체 파일이 아닌 일부 데이터만 반영한 결과일 수 있으므로 정상적인 분석 결과로 취급해서는 안 된다.

### 3.7. 파일 처리 상태 종합

| 상황 | Open | Read | Parsing | 최종 상태 |
|---|---|---|---|---|
| 정상 파일 | 성공 | 성공 | 성공 | Normal EOF |
| 잘못된 데이터 포함 | 성공 | 성공 | 일부 실패 | Normal EOF |
| 빈 파일 | 성공 | 읽을 데이터 없음 | 미실행 | Normal EOF |
| 빈 줄 포함 | 성공 | 성공 | 실패 가능 | Normal EOF |
| 존재하지 않는 파일 | 실패 | 미실행 | 미실행 | Open Error |
| 읽기 오류 발생 | 성공 | 실패 | 처리 중단 | Read Error |

잘못된 데이터가 포함된 파일이라도 파일 자체의 읽기 과정이 정상적으로 종료될 수 있다.

파일 입출력의 성공 여부와 데이터의 유효성은 독립적으로 판단해야 한다.

## 4. Input Validation

### 4.1. Parsing Failure

Parsing Failure는 입력 문자열을 프로그램에서 요구하는 데이터 형식으로 변환하지 못한 상황이다.

```c
int result = sscanf(line, "%15s %3d", name, &score);
```

이름과 점수를 모두 추출해야 하므로 성공적으로 대입된 항목의 개수가 2인지 검사한다.

```c
if (result != 2) {
    invalid++;
    continue;
}
```

| 입력 문자열 | sscanf 반환값 | 판단 |
|---|---:|---|
| `Kim 80` | 2 | 파싱 성공 |
| `Lee 100` | 2 | 파싱 성공 |
| `Park abc` | 1 | 파싱 실패 |
| `Kim` | 1 | 파싱 실패 |
| `\n` | EOF | 파싱 실패 |
| `Lee 101` | 2 | 파싱 성공 |

`sscanf()`에서 반환하는 EOF는 문자열 파싱 과정에서 첫 번째 변환이 완료되기 전에 입력 실패가 발생했다는 의미이다.

이 값은 파일 스트림의 EOF 표시와 직접적인 관계가 없다.

### 4.2. Validation Failure

Validation Failure는 문자열을 필요한 자료형으로 변환하는 데 성공했지만, 변환된 데이터가 프로그램의 허용 범위 또는 규칙을 만족하지 못한 상황이다.

```c
if (score < 0 || score > 100) {
    invalid++;
    continue;
}
```

| 입력 | 파싱 | 유효성 검사 |
|---|---|---|
| `Kim 80` | 성공 | 성공 |
| `Lee 0` | 성공 | 성공 |
| `Park 100` | 성공 | 성공 |
| `Choi -1` | 성공 | 실패 |
| `Kim 101` | 성공 | 실패 |
| `Lee abc` | 실패 | 수행하지 않음 |

점수 101은 정수로 변환할 수 있으므로 파싱에는 성공한다.

그러나 프로그램에서 허용하는 점수 범위를 초과하므로 유효성 검사에는 실패한다.

### 4.3. 두 실패 유형의 차이

| 구분 | Parsing Failure | Validation Failure |
|---|---|---|
| 검사 대상 | 입력 형식 및 변환 여부 | 변환된 데이터의 허용 조건 |
| 예시 | `Kim abc` | `Kim 101` |
| 정수 변환 | 실패 | 성공 |
| 점수 범위 검사 | 수행하지 않음 | 수행함 |
| 파일 읽기 오류 | 해당 없음 | 해당 없음 |
| 처리 방법 | 잘못된 데이터 집계 | 잘못된 데이터 집계 |

입력 처리 과정은 다음과 같이 구분할 수 있다.

```text
파일 열기
    ↓
문자열 읽기
    ↓
Parsing
    ├── 실패 → Parsing Failure
    ↓
Validation
    ├── 실패 → Validation Failure
    ↓
Valid Data
```

각 단계의 실패 원인을 구분하면 프로그램의 오류 분석 및 디버깅이 쉬워진다.

### 4.4. 파싱 성공과 완전한 입력 검증의 차이

`sscanf()`의 반환값이 2라고 해서 원본 문자열 전체가 올바른 형식이라는 보장은 없다.

| 입력 | `%3d` 변환값 | 잠재적인 문제 |
|---|---:|---|
| `Kim 80abc` | 80 | 문자 잔여 |
| `Kim 85.5` | 85 | 소수 부분 무시 |
| `Kim 1000` | 100 | 입력 너비에 따른 부분 변환 |

이러한 문제를 해결하려면 추가 문자 검사 또는 이전에 학습한 `strtol()`을 활용하여 입력 전체의 유효성을 확인해야 한다.

이번 실습의 주요 목적은 파일 상태 분석이므로 엄격한 문자열 파싱은 별도의 개선 대상으로 구분한다.

## 5. 실행 결과 예측

### 5.1. 검증용 파일 구성

원본 실습 파일의 내용을 확인할 수 없어 기존 Student 프로그램을 기반으로 다음과 같은 재현용 데이터를 구성하였다.

**normal.txt**

```text
Kim 80
Lee 100
```

**invalid.txt**

```text
Kim 80
Park abc
Lee 101
Choi 0
```

**empty.txt**

```text
```

데이터가 전혀 없는 0 bytes 파일이다.

**blank.txt**

개행 문자 `\n` 하나만 존재하는 파일이다.

**missing.txt**

실제로 생성하지 않은 파일이다.

### 5.2. 실행 결과 예측

| File | Open | Iterations | Valid | Invalid | EOF |
|---|---|---:|---:|---:|---|
| normal.txt | Success | 2 | 2 | 0 | True |
| invalid.txt | Success | 4 | 2 | 2 | True |
| empty.txt | Success | 0 | 0 | 0 | True |
| blank.txt | Success | 1 | 0 | 1 | True |
| missing.txt | Failed | N/A | N/A | N/A | N/A |

Iterations는 `fgets()`에 성공하여 반복문 내부가 실행된 횟수를 의미한다.

파일 읽기 오류가 발생하지 않고 EOF까지 읽는 경우, `fgets()`의 전체 호출 횟수는 반복문 실행 횟수보다 한 번 더 많다.

### 5.3. fgets 호출 횟수 분석

| File | 성공한 읽기 | 종료를 위한 읽기 | 전체 호출 횟수 |
|---|---:|---:|---:|
| normal.txt | 2 | 1 | 3 |
| invalid.txt | 4 | 1 | 5 |
| empty.txt | 0 | 1 | 1 |
| blank.txt | 1 | 1 | 2 |
| missing.txt | 0 | 0 | 0 |

빈 파일에서는 반복문 내부가 한 번도 실행되지 않더라도 EOF에 도달하기 위한 읽기 시도는 한 번 발생한다.

### 5.4. invalid.txt 실행 추적

| Read | Name | Score | Parsing | Validation | Valid | Invalid |
|---|---|---:|---|---|---:|---:|
| 초기 상태 | - | - | - | - | 0 | 0 |
| 1 | Kim | 80 | PASS | PASS | 1 | 0 |
| 2 | Park | - | FAIL | N/A | 1 | 1 |
| 3 | Lee | 101 | PASS | FAIL | 1 | 2 |
| 4 | Choi | 0 | PASS | PASS | 2 | 2 |
| EOF | - | - | - | - | 2 | 2 |

정상적인 입력과 잘못된 입력을 구분하여 각각 독립적으로 집계한다.

잘못된 데이터를 발견하더라도 전체 파일 읽기를 중단하지 않고 다음 데이터를 계속 처리한다.

### 5.5. 상태 불변식

성공적으로 읽은 모든 버퍼를 유효 또는 무효 데이터로 분류하는 이번 실습에서는 다음 관계가 성립해야 한다.

`iterations = valid + invalid`

잘못된 데이터를 세부 유형으로 구분한다면 다음 관계도 성립한다.

`invalid = parsing_failure + validation_failure`

이러한 관계를 상태 불변식(Invariant)으로 활용하면 count 관리 과정에서 발생하는 오류를 발견할 수 있다.

## 6. 실제 실행 결과

### 6.1. 검증 환경

| 항목 | 내용 |
|---|---|
| 언어 | C |
| 컴파일러 | GCC |
| 표준 | C17 |
| 경고 옵션 | -Wall -Wextra -Wpedantic |
| 입력 방식 | fgets |
| 파싱 방식 | sscanf |
| 파일 상태 검사 | feof, ferror |
| 테스트 파일 | 5종 |

아래 결과는 12월 16일 원본 제출 코드가 아닌 별도로 작성한 재현용 프로그램의 실제 실행 결과이다.

### 6.2. 검증 코드

```c
#include <stdio.h>

int main(int argc, char **argv)
{
    if (argc != 2) {
        return 2;
    }

    FILE *fp = fopen(argv[1], "r");

    if (fp == NULL) {
        perror("fopen");
        return 1;
    }

    char line[64];
    char name[16];
    int score;

    size_t iterations = 0;
    size_t valid = 0;
    size_t invalid = 0;
    size_t parsing_failure = 0;
    size_t validation_failure = 0;

    while (fgets(line, sizeof(line), fp) != NULL) {
        iterations++;

        int result = sscanf(
            line, "%15s %3d", name, &score
        );

        if (result != 2) {
            invalid++;
            parsing_failure++;
        } else if (score < 0 || score > 100) {
            invalid++;
            validation_failure++;
        } else {
            valid++;
        }
    }

    int error = ferror(fp) != 0;
    int eof = feof(fp) != 0;

    printf("Iterations: %zu\n", iterations);
    printf("Valid: %zu\n", valid);
    printf("Invalid: %zu\n", invalid);
    printf("Parsing failures: %zu\n", parsing_failure);
    printf("Validation failures: %zu\n", validation_failure);
    printf("EOF: %d\n", eof);
    printf("Error: %d\n", error);

    int close_error = fclose(fp) == EOF;

    return error || !eof || close_error;
}
```

위 코드는 검증에 사용한 프로그램과 동일한 처리 로직을 가지며, 출력 형식과 변수 이름을 학습 기록에 맞게 정리한 버전이다.

### 6.3. 실행 결과

| File | Valid | Invalid | Status | Exit Code |
|---|---:|---:|---|---:|
| normal.txt | 2 | 0 | Normal EOF | 0 |
| invalid.txt | 2 | 2 | Normal EOF | 0 |
| empty.txt | 0 | 0 | Normal EOF | 0 |
| blank.txt | 0 | 1 | Normal EOF | 0 |
| missing.txt | N/A | N/A | Open Error | 1 |

### 6.4. 실제 스트림 상태

| File | Iterations | feof | ferror |
|---|---:|---:|---:|
| normal.txt | 2 | 1 | 0 |
| invalid.txt | 4 | 1 | 0 |
| empty.txt | 0 | 1 | 0 |
| blank.txt | 1 | 1 | 0 |
| missing.txt | 0 | N/A | N/A |

위 표의 feof와 ferror는 반환값을 0 또는 1로 정규화하여 기록한 값이다.

### 6.5. 세부 오류 집계

| File | Parsing Failure | Validation Failure | Total Invalid |
|---|---:|---:|---:|
| normal.txt | 0 | 0 | 0 |
| invalid.txt | 1 | 1 | 2 |
| empty.txt | 0 | 0 | 0 |
| blank.txt | 1 | 0 | 1 |
| missing.txt | N/A | N/A | N/A |

### 6.6. 예상 결과와 실제 결과 비교

| 검증 항목 | 결과 |
|---|---|
| 정상 파일 처리 | 예상과 일치 |
| 비정상 데이터 처리 | 예상과 일치 |
| 빈 파일 처리 | 예상과 일치 |
| 빈 줄 처리 | 예상과 일치 |
| 존재하지 않는 파일 처리 | 예상과 일치 |

- 전체 테스트: 5개
- 예상 결과 일치: 5개
- 불일치: 0개
- 재현용 테스트 통과율: 100%

### 6.7. 결과 분석

invalid.txt와 blank.txt에서는 잘못된 데이터가 발생하였지만 `ferror()`는 0이었다.

이는 데이터 파싱 실패가 파일 읽기 오류를 의미하지 않음을 보여준다.

또한 empty.txt는 유효 데이터와 무효 데이터가 모두 0개였지만 정상적으로 EOF에 도달하였다.

missing.txt는 파일을 열지 못했으므로 EOF 상태를 검사할 대상 자체가 존재하지 않았다.

이번 검증에서는 실제 저장 장치 오류 등의 읽기 오류를 강제로 발생시키지는 않았다.

## 7. Technical English

### 7.1. Vocabulary

| Vocabulary | Meaning | Technical Definition |
|---|---|---|
| Stream | 스트림 | A sequence of data used for input or output. |
| Pathname | 경로명 | A name that identifies the location of a file or directory. |
| Readable | 읽을 수 있는 | Accessible for reading data. |
| Return value | 반환값 | A value produced by a function when it returns. |
| Error indicator | 오류 표시 | A status indicator that records an input or output error. |
| End-of-file | 파일 끝 | A condition indicating that no further input is available. |
| Input failure | 입력 실패 | A failure to obtain the required input. |
| Conversion | 변환 | The process of changing data into another representation. |
| Assignment | 대입 | Storing a value in a destination object. |
| File permission | 파일 권한 | Rules that determine permitted access to a file. |
| Buffer | 버퍼 | A memory area used to hold data temporarily. |
| Whitespace | 공백 문자 | Characters such as spaces, tabs, and newlines. |

### 7.2. 주요 기술 영어 표현

| English | Korean |
|---|---|
| The function returns NULL. | 함수는 NULL을 반환한다. |
| The file is opened in read mode. | 파일은 읽기 모드로 열린다. |
| The end-of-file indicator is set. | EOF 표시가 설정된다. |
| A read error occurred. | 읽기 오류가 발생하였다. |
| No characters were read. | 읽은 문자가 없다. |
| The conversion failed. | 변환에 실패하였다. |
| The input is out of range. | 입력값이 허용 범위를 벗어났다. |
| Check the return value. | 반환값을 확인한다. |
| The stream must be closed. | 스트림을 닫아야 한다. |
| The function returns a nonzero value. | 함수는 0이 아닌 값을 반환한다. |

### 7.3. Documentation Summary

**Purpose**

The purpose of `fgets()` is to read characters from an input stream and store them in a character buffer.

fgets의 목적은 입력 스트림에서 문자를 읽어 문자 버퍼에 저장하는 것이다.

**Requirement**

The program must provide a valid input stream and a sufficiently large destination buffer.

프로그램은 유효한 입력 스트림과 충분한 크기의 대상 버퍼를 제공해야 한다.

**Precaution**

A NULL return value does not necessarily indicate a read error. The program should check the end-of-file and error indicators to determine why input stopped.

NULL 반환값이 반드시 읽기 오류를 의미하는 것은 아니다. 입력이 종료된 원인을 판단하기 위해 EOF 표시와 오류 표시를 확인해야 한다.

### 7.4. Function Documentation

| Function | English Summary |
|---|---|
| `fopen()` | Opens a file and returns a pointer to its associated stream. |
| `fgets()` | Reads characters from a stream into a buffer. |
| `feof()` | Tests whether the end-of-file indicator is set. |
| `ferror()` | Tests whether the error indicator is set. |
| `clearerr()` | Clears the end-of-file and error indicators. |
| `fclose()` | Closes an open stream. |
| `sscanf()` | Parses formatted input from a string. |

### 7.5. 기술 문서 독해 시 확인할 항목

| 항목 | 확인 내용 |
|---|---|
| Purpose | 함수의 사용 목적 |
| Parameters | 각 매개변수의 역할 |
| Return Value | 성공 및 실패 시 반환값 |
| Requirements | 함수 사용에 필요한 전제 조건 |
| Error Handling | 오류 발생 시 처리 방법 |
| Notes | 예외 사항 및 주의점 |
| Undefined Behavior | 정의되지 않은 동작이 발생하는 조건 |

단순히 영어 문장을 번역하는 것보다 함수가 무엇을 입력받고 무엇을 반환하며 어떤 상황에서 실패하는지를 정확하게 파악하는 것이 중요하다.

## 8. Security

### 8.1. 정상적인 빈 로그 파일

보안 로그 분석 프로그램에서 빈 로그 파일은 정상적으로 존재할 수 있다.

예를 들어 기록 대상 기간에 로그에 남길 이벤트가 없었다면 파일에 데이터가 존재하지 않을 수 있다.

```text
File opened successfully
Valid records: 0
Invalid records: 0
Status: Normal EOF
```

이 경우 분석 프로그램은 정상적으로 파일을 읽고 종료한 것이다.

다만 빈 로그 파일이 반드시 보안 사고가 없었다는 의미는 아니다.

로그 수집 기능의 중단, 로그 초기화, 설정 오류 등의 가능성도 고려해야 한다.

### 8.2. 존재하지 않는 로그 파일

로그 파일이 존재하지 않으면 분석에 필요한 입력 데이터를 확보하지 못한 상태이다.

```text
File open failed
Status: Open Error
```

이 경우 분석된 이벤트 수를 단순히 0개라고 보고하면 잘못된 보안 판단이 발생할 수 있다.

다음 두 상황은 명확하게 구분해야 한다.

| 상황 | 의미 |
|---|---|
| 정상 파일에서 이벤트 0개 확인 | 분석 가능한 데이터에서 이벤트가 발견되지 않음 |
| 파일 열기 실패 | 분석에 필요한 데이터를 확보하지 못함 |

관측 대상의 데이터가 존재하지 않는 것과 관측 자체에 실패한 것은 서로 다른 상황이다.

### 8.3. 파일 읽기 오류

로그 파일의 일부를 읽은 이후 읽기 오류가 발생할 수 있다.

이 경우 분석된 데이터는 전체 로그의 일부에 불과할 수 있다.

예를 들어 다음과 같은 상황을 가정한다.

```text
Total records in source: 1000
Successfully processed: 300
Detected events: 0
Status: Read Error
```

300개의 데이터에서 보안 이벤트가 발견되지 않았다는 사실만으로 전체 1,000개의 데이터가 안전하다고 판단할 수 없다.

부분적으로 처리된 분석 결과는 불완전한 결과임을 명시해야 한다.

### 8.4. 분석 결과의 신뢰성

로그 분석 결과의 신뢰성을 확보하기 위해서는 데이터의 내용뿐만 아니라 입력 데이터의 확보 여부와 분석 완료 여부도 확인해야 한다.

| 분석 상태 | 결과의 해석 |
|---|---|
| Normal EOF | 읽기 과정이 정상적으로 종료됨 |
| Normal EOF with Invalid Records | 읽기는 완료했지만 일부 데이터 분석 실패 |
| Empty File | 읽을 데이터가 존재하지 않음 |
| Open Error | 데이터 확보 실패 |
| Read Error | 불완전한 분석 가능성 |
| Parsing Failure | 특정 레코드의 형식 분석 실패 |
| Validation Failure | 특정 레코드가 허용 조건을 위반함 |

분석 성공 여부를 단일 bool 값으로만 관리하기보다는 각 실패 원인을 구분하여 기록하는 것이 적절하다.

### 8.5. Unchecked Return Value

파일 입출력 함수의 반환값을 검사하지 않으면 이후 프로그램이 잘못된 데이터를 사용하거나 유효하지 않은 자원에 접근할 수 있다.

| 함수 | 검사해야 하는 결과 |
|---|---|
| fopen | NULL 여부 |
| fgets | NULL 여부 |
| sscanf | 성공적으로 대입된 항목 수 |
| feof | EOF 표시 상태 |
| ferror | 오류 표시 상태 |
| fclose | 파일 닫기 성공 여부 |

반환값 검사는 프로그램의 안정성과 신뢰성을 확보하기 위한 기본적인 보안 코딩 원칙이다.

### 8.6. Resource Leak

파일을 성공적으로 열었다면 정상 종료 및 오류 종료 과정에서 파일 스트림을 적절하게 닫아야 한다.

```text
Acquire resource
       ↓
Check resource
       ↓
Use resource
       ↓
Release resource
```

이는 이전에 학습한 malloc, realloc, free를 이용한 메모리 관리와 동일한 자원 관리 원칙을 가진다.

### 8.7. 입력 줄의 완전성

고정된 크기의 버퍼를 사용하는 `fgets()`는 긴 입력 줄을 여러 번에 나누어 읽을 수 있다.

따라서 반복문 실행 횟수가 실제 파일의 줄 수와 항상 일치하는 것은 아니다.

로그 분석 프로그램에서 이러한 차이를 고려하지 않으면 하나의 로그 레코드를 여러 레코드로 처리하거나 일부 데이터만 분석할 수 있다.

엄격한 분석 프로그램에서는 다음 항목을 확인해야 한다.

- 입력 줄이 버퍼 크기를 초과하는지
- 레코드 전체가 정상적으로 읽혔는지
- 문자열 변환 이후 잔여 문자가 존재하는지
- 잘못된 레코드 이후에도 정상적인 읽기가 가능한지
- 집계 결과가 전체 파일을 반영하는지

### 8.8. 관련 취약점 분류

| 취약점 | CWE ID |
|---|---|
| Unchecked Return Value | CWE-252 |
| Improper Input Validation | CWE-20 |
| Improper Check for Unusual or Exceptional Conditions | CWE-754 |
| NULL Pointer Dereference | CWE-476 |
| Missing Release of Resource | CWE-772 |
| Improper Handling of Exceptional Conditions | CWE-755 |

위 분류는 파일 처리 과정에서 발생할 수 있는 잠재적인 오류 유형을 이해하기 위한 참고 자료이다.

실제 프로그램의 취약점은 구체적인 코드와 오류 발생 조건을 기준으로 판단해야 한다.

### 8.9. 보안 분야 활용

| 분야 | 활용 사례 |
|---|---|
| SOC | 보안 이벤트 및 경보 로그 집계 |
| DFIR | 시스템 로그 및 디지털 증거 처리 |
| Threat Hunting | 의심스러운 이벤트 탐색 |
| Penetration Testing | 도구 실행 결과 및 대상 정보 파싱 |
| Network Security | 방화벽 및 네트워크 접근 로그 분석 |
| Malware Analysis | 분석 도구의 출력 및 실행 기록 처리 |
| System Programming | 운영체제 자원 및 입출력 오류 관리 |

파일을 성공적으로 읽는 것과 파일을 신뢰할 수 있는 방식으로 분석하는 것은 서로 다른 문제이다.

## 9. 주요 구문 및 알고리즘

### 9.1. 주요 구문

| 구문 | 활용 목적 |
|---|---|
| `fp == NULL` | 파일 열기 실패 검사 |
| `fgets(line, sizeof(line), fp)` | 파일 데이터 읽기 |
| `feof(fp)` | EOF 표시 확인 |
| `ferror(fp)` | 입출력 오류 표시 확인 |
| `clearerr(fp)` | EOF 및 오류 표시 초기화 |
| `result != 2` | 파싱 실패 판단 |
| `score < 0 \|\| score > 100` | 점수 유효성 검사 |
| `valid++` | 유효 데이터 집계 |
| `invalid++` | 잘못된 데이터 집계 |
| `fclose(fp)` | 파일 스트림 반환 |
| `return 1` | 비정상 종료 상태 전달 |

### 9.2. 시간 복잡도

| 연산 | 시간 복잡도 |
|---|---|
| 한 줄 읽기 | O(m) |
| 문자열 파싱 | O(m), 실습 형식 기준 |
| 점수 범위 검사 | O(1) |
| 유효 및 무효 데이터 집계 | O(1) |
| EOF 상태 확인 | 일반적으로 O(1) |
| 오류 상태 확인 | 일반적으로 O(1) |
| 전체 파일 순차 처리 | O(N) |

- m: 처리하는 입력 문자열의 길이
- N: 전체 파일 데이터의 크기

각 레코드의 길이가 일정한 상수로 제한되어 있다면 n개의 레코드를 처리하는 전체 시간 복잡도는 O(n)이다.

### 9.3. 공간 복잡도

파일 전체의 데이터를 별도의 배열에 저장하지 않고 고정된 입력 버퍼와 집계 변수만 사용한다.

따라서 입력 파일의 크기가 증가하더라도 추가적인 메모리 사용량은 일정하게 유지된다.

`Auxiliary Space Complexity = O(1)`

이러한 스트리밍 처리 방식은 대용량 로그 분석 프로그램에서 효율적인 메모리 사용을 가능하게 한다.

## 10. 학습 회고

### 10.1. 새롭게 이해한 개념

- EOF의 정확한 의미
- 파일의 끝과 EOF 표시의 차이
- fgets 반환값과 스트림 상태의 관계
- feof와 ferror의 역할 차이
- 정상적인 EOF와 파일 읽기 오류의 구분
- 빈 파일과 빈 줄의 차이
- 파일 열기 실패와 파일 읽기 실패의 차이
- Parsing Failure와 Validation Failure의 구분
- 함수의 반환값과 프로그램 내부 상태의 관계
- 상태별 실행 결과 예측
- 로그 분석 결과의 신뢰성과 완전성

### 10.2. 이전 학습에서 활용한 개념

| 학습 날짜 | 기존 학습 내용 | 이번 실습에서의 활용 |
|---|---|---|
| 11.27 | fgets와 개행 제거 | 빈 줄 및 문자열 읽기 |
| 12.02 | 문자열 바이트 분석 | 개행 문자와 널 문자 구분 |
| 12.04 | 입력 검증 및 strtol | 파싱 실패와 유효성 검사 실패 구분 |
| 12.06 | count 및 경계값 | 유효·무효 데이터 개수 관리 |
| 12.07 | malloc과 free | 자원 확보 및 반환 |
| 12.09 | 드모르간 법칙 | 점수의 허용 및 거부 조건 |
| 12.11 | 메모리 실패 처리 | 반환값과 실패 상태 검사 |
| 12.13 | 실행 추적 및 디버깅 | 반복 횟수와 변수 상태 분석 |
| 12.14 | File Input and Parsing | 파일 상태 분석으로 확장 |

### 10.3. 이전 오개념 중 점검한 부분

다음 항목은 이전 학습에서 보완이 필요했던 개념 및 이번 학습의 주요 오개념 점검 대상이다.

| 잘못된 이해 | 올바른 이해 |
|---|---|
| EOF는 파일 끝에 존재하는 문자이다. | 파일 끝 등의 상태를 나타내는 상수이다. |
| fgets는 파일 끝에서 EOF를 반환한다. | 더 읽을 문자가 없으면 NULL을 반환한다. |
| feof는 다음 읽기의 성공 여부를 알려준다. | 이미 설정된 EOF 표시를 확인한다. |
| fgets가 NULL이면 항상 오류이다. | 정상 EOF 또는 읽기 오류일 수 있다. |
| 빈 파일과 빈 줄은 동일하다. | 실제 읽을 데이터의 존재 여부가 다르다. |
| 파일 열기 실패는 EOF이다. | 유효한 스트림을 확보하지 못한 상태이다. |
| sscanf의 실패는 파일 읽기 오류이다. | 문자열 파싱 과정의 실패이다. |
| sscanf가 2를 반환하면 입력은 항상 유효하다. | 변환 성공 이후 별도의 유효성 검사가 필요하다. |
| 점수 0은 잘못된 데이터이다. | 허용 범위에 포함되는 정상 데이터이다. |
| 분석된 이벤트가 0개면 시스템은 안전하다. | 데이터 확보 및 분석 완료 여부도 확인해야 한다. |

### 10.4. 실행 추적 능력 점검

12월 13일 주간 평가에서는 포인터 및 동적 배열의 실행 결과 예측 영역에서 상대적으로 많은 감점이 발생하였다.

이번 학습에서는 다음 상태를 실행 전에 예측하고 실제 결과와 비교하는 방식으로 복습한다.

- fgets 호출 횟수
- 반복문 내부 실행 횟수
- 파싱 성공 및 실패 여부
- valid와 invalid의 변화
- EOF 표시 설정 시점
- 오류 발생 시 프로그램 종료 상태

```text
Predict
   ↓
Execute
   ↓
Observe
   ↓
Compare
   ↓
Explain
```

코드를 작성하는 능력뿐만 아니라 각 함수가 실행된 이후 프로그램의 상태가 어떻게 변경되는지를 설명하는 능력을 함께 향상하는 것을 목표로 한다.

### 10.5. 추가 복습이 필요한 부분

| 우선순위 | 학습 주제 | 목표 |
|---:|---|---|
| 1 | feof와 ferror | 두 함수의 반환값과 역할 설명 |
| 2 | 실행 결과 예측 | 반복 횟수 및 집계 변수 추적 |
| 3 | 함수 반환값 | fgets와 sscanf의 반환값 구분 |
| 4 | Parsing과 Validation | 실패 유형을 독립적으로 분석 |
| 5 | 입력 줄 잘림 | 긴 레코드의 정확한 처리 |
| 6 | strtol | 엄격한 정수 변환 검사 |
| 7 | File Status | 정상 종료와 오류 종료 구분 |
| 8 | perror와 errno | 시스템 오류 원인 분석 |
| 9 | Technical English | 기술 문서의 반환값 및 주의사항 독해 |
| 10 | Log Analysis | 유효한 로그 데이터의 분류 및 집계 |

### 10.6. 종합 학습 회고

12월 14일에는 파일을 열고 데이터를 읽어 필요한 정보를 추출하는 기본적인 파일 입출력 과정을 다루었다.

이번 학습에서는 파일 읽기의 성공 여부뿐만 아니라 읽기가 종료된 이유와 입력 데이터가 유효하지 않은 이유를 구분하는 과정으로 확장하였다.

특히 정상적인 EOF, 빈 파일, 파일 열기 실패, 파일 읽기 오류는 각각 다른 상태이며 서로 동일하게 처리해서는 안 된다.

또한 데이터 파싱에 성공하였더라도 프로그램에서 요구하는 허용 조건을 만족하지 않을 수 있으므로 파싱과 유효성 검사를 분리해야 한다.

이러한 개념은 이후 시스템 프로그래밍, 보안 로그 분석 및 신뢰할 수 있는 데이터 처리 프로그램을 구현하는 데 필요한 기반이 된다.

## 11. 학습 평가

### 11.1. 평가 구성

| 평가 항목 | 배점 | 획득 점수 |
|---|---:|---|
| 객관식 | 20 | 미확인 |
| 서술형 | 25 | 미확인 |
| 실행 결과 예측 | 25 | 미확인 |
| 코드 구현 및 검증 | 20 | 미확인 |
| 기술 영어 | 10 | 미확인 |
| 합계 | 100 | 미확인 |

**최종 점수:** Pending / 100

**최종 판정:** 채점 결과 확인 필요

### 11.2. 구현 검증 기록

| 검증 항목 | 재현용 테스트 결과 |
|---|---|
| 정상 파일 열기 | PASS |
| 정상 데이터 읽기 | PASS |
| 유효 데이터 집계 | PASS |
| Parsing Failure 처리 | PASS |
| Validation Failure 처리 | PASS |
| 빈 파일 처리 | PASS |
| 빈 줄 처리 | PASS |
| 존재하지 않는 파일 처리 | PASS |
| 정상 EOF 확인 | PASS |
| ferror 상태 확인 | 정상 입력에서 오류 없음 확인 |
| 예상 결과와 실제 결과 비교 | 5/5 일치 |
| 실제 파일 읽기 오류 재현 | 미검증 |
| 긴 입력 줄 처리 | 추가 검증 필요 |
| 엄격한 문자열 전체 검증 | 추가 개선 필요 |

위 결과는 재현용 프로그램의 기술적 검증 결과이며 개인 학습 평가 점수와는 구분한다.

### 11.3. 이전 평가 기록

| Date | Topic | Score |
|---|---|---:|
| 12.07 | Dynamic Memory Allocation | 88 |
| 12.09 | De Morgan's Laws | 99 |
| 12.11 | Dynamic Array and realloc | 89 |
| 12.13 | Week 3 Review and Debugging | 80 |
| 12.14 | File Input and Parsing | 88 |
| 12.16 | EOF and File Status | Pending |

기존 5회 평가 평균은 88.8점이다.

12월 16일에는 실행 결과 예측과 기술 영어가 별도의 평가 영역으로 포함되었다.

이전 평가에서 확인된 개념 서술 및 실행 추적 능력의 부족한 부분을 중점적으로 점검할 수 있는 구성이다.

## 12. 핵심 키워드

**C Programming**

`FILE` · `fopen` · `fgets` · `fclose` · `sscanf` · `feof` · `ferror` · `clearerr` · `EOF` · `NULL`

**File I/O**

`File Stream` · `End-of-File Indicator` · `Error Indicator` · `Empty File` · `Blank Line` · `Open Error` · `Read Error`

**Data Processing**

`Parsing Failure` · `Validation Failure` · `Input Validation` · `Record Processing` · `Sequential Processing` · `State Invariant`

**Debugging**

`Execution Tracing` · `State Tracking` · `Return Value` · `Boundary Value Analysis` · `Expected Result` · `Actual Result`

**Technical English**

`Stream` · `Pathname` · `Readable` · `Return Value` · `Error Indicator` · `Requirement` · `Precaution`

**Security**

`Resource Leak` · `Unchecked Return Value` · `Improper Input Validation` · `Error Handling` · `Data Integrity` · `Log Analysis` · `Analysis Reliability`

---

**Language:** C

**Category:** File I/O / Error Handling / Technical English / Secure Programming

**Week:** 4

**Date:** 2026.12.16

**Reference Tests:** 5/5 Passed

**Assessment Score:** Pending

**Status:** Reference Implementation Verified / Assessment Pending
