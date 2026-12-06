#include <stdio.h>
#include <string.h>
#include <stdbool.h>
#include <stdlib.h>
#include <errno.h>

typedef struct Student {
    char name[16];
    int score;
} Student;

// 앞에서 제공한 read_line 함수 작성
int read_line(char *buf, int size)
{
    if (fgets(buf, size, stdin) == NULL) {
        return 0;
    }

    char *newline = strchr(buf, '\n');

    if (newline != NULL) {
        *newline = '\0';
        return 1;
    }

    int ch = getchar();

    if (ch == '\n') {
        return 1;
    }

    if (ch == EOF) {
        return ferror(stdin) ? 0 : 1;
    }

    while ((ch = getchar()) != '\n' && ch != EOF) {
    }

    return -1;
}

int main(void)
{
    Student students[3] = {0};

    const size_t capacity = sizeof(students) / sizeof(students[0]);

    size_t count = 0;

    while (count < capacity) {
        char name_input[64] = {0};
        char score_input[64] = {0};

        // TODO 1:
        // 현재 입력할 학생의 번호 출력
        printf("Enter student %zu name: ", count + 1);

        // TODO 2:
        // read_line으로 이름 입력
        // 반환값 검사
        int result = read_line(name_input, sizeof(name_input));
        if(result == 0) break;
        if(result == -1) continue;

        // TODO 3:
        // 이름의 길이와 빈 이름 검사
        // 잘못된 이름이면 continue
        if(strlen(name_input) >= sizeof(students[count].name)){
            printf("Invalid name. Try again.\n");
            continue;
        }
        else if(name_input[strspn(name_input,  " \t\r\v\f")] == '\0'){
            printf("Invalid name. Try again.\n");
            continue;
        }

        // TODO 4:
        // read_line으로 점수 입력
        // 반환값 검사
        printf("Enter Score: ");
        result = read_line(score_input, sizeof(score_input));

        if(result == 0) break;
        if(result == -1){
            printf("Input too long. Try again.\n");
            continue;
        }

        // TODO 5:
        // strtol을 사용한 정수 변환
        // 변환 실패 여부 검사
        char *endptr;
        errno = 0;

        long score = strtol(score_input, &endptr, 10);

        if (endptr == score_input || *endptr != '\0' || errno == ERANGE) {
            printf("Invalid score. Try again.\n");
            continue;
        }


        // TODO 6:
        // 점수가 0~100 범위인지 검사
        if (score < 0 || score > 100) {
            printf("Invalid score. Try again.\n");
            continue;
        }

        // TODO 7:
        // 모든 검증을 통과한 경우에만
        // 이름과 점수를 구조체에 저장
        strcpy(students[count].name, name_input);
        students[count].score = (int)score;
        printf("Student saved.\n");


        // TODO 8:
        // 저장된 학생 수 증가
        count++;
    }

    printf("\n===== Student List =====\n");

    // TODO 9:
    // 실제 저장된 학생만 반복문으로 출력
    for(size_t i = 0; i < count; i++){
    printf("Student %zu: %s, %d\n", i + 1, students[i].name, students[i].score);
}
    // TODO 10:
    // 최종 저장 인원수 출력
    printf("Total students: %zu\n", count);
    return 0;
}
