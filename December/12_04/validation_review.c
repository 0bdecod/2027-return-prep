#include <stdio.h>
#include <string.h>
#include <stdbool.h>

typedef struct Student {
    char name[16];
    int score;
} Student;

int main(void)
{
    Student students[4] = {
        {"", 85},
        {"Alice", 0},
        {"Bob", 100},
        {"Charlie", 101}
    };

    size_t count = 0;

    for (int i = 0; i < 4; i++) {

        // TODO 1: 이름이 비어 있지 않은지 검사
        bool name_valid = false;
        if(strlen(students[i].name) > 0){
            name_valid = true;
        }

        // TODO 2: 점수가 0~100 범위인지 검사
        bool score_valid = false;
        if(students[i].score >= 0 && students[i].score <= 100){
            score_valid = true; 
        }

        // TODO 3: 두 조건을 결합
        bool accepted = name_valid && score_valid;

        if (accepted) {
            count++;
        }

        printf("Name: %s, Score: %d, Result: %s\n", students[i].name, students[i].score, accepted ? "Accepted" : "Rejected");
    }

    printf("Valid students: %zu\n", count);

    return 0;
}
