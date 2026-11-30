#include <stdio.h>

typedef struct student{
    char name[16];
    int score;
} student;

int main(void)
{
    // TODO 1: Student 자료형 변수 선언 및 초기화
    // 이름: Alice
    // 점수: 85
    student s1 = {"Alice", 85};

    // TODO 2: 학생 이름 출력
    printf("Name: %s\n", s1.name);

    // TODO 3: 학생 점수 출력
    printf("Score: %d\n", s1.score);

    // TODO 4: 학생 점수를 95로 변경
    s1.score = 95;

    // TODO 5: 변경된 점수 출력
    printf("Update score: %d", s1.score);

    return 0;
}
