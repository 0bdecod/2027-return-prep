#include <stdio.h>

typedef struct student {
    char name[16];
    int score;
} student;

int main(void) {
    student students[3] = {
        // TODO 1: 학생 세 명의 이름과 점수 초기화
        {"Alice", 85},
        {"Bob", 92},
        {"Charlie", 78}
    };

    // TODO 2: 반복문을 사용하여
    // 세 학생의 이름과 점수 출력
    int sum = 0, max = students[0].score;
    int maxIndex = 0;
    for(int i = 0; i < 3; i++){
        printf("Student %d: %s, %d\n", i + 1, students[i].name, students[i].score);
        sum += students[i].score;

        if(max < students[i].score){
            max = students[i].score;
            maxIndex = i;
        }
    }

    printf("Sum of Score: %d\n", sum);
    printf("Average Score: %.2f\n", (float)sum / 3);
    printf("Highest Score: %d\n", max);
    printf("Highest Score Student: %s\n", students[maxIndex].name);

    printf("Student size: %zu\n", sizeof(student));
    printf("Name size: %zu\n", sizeof(students[0].name));
    printf("Score size: %zu\n", sizeof(students[0].score));
    printf("Array size: %zu\n", sizeof(students));

    printf("Student count: %zu\n", sizeof(students) / sizeof(students[0]));

    students[1].score = 100;

    return 0;
}
