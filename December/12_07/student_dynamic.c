#include <stdio.h>
#include <stdlib.h>

typedef struct {
    char name[16];
    int score;
} Student;

int main(void)
{
    size_t capacity = 2;
    size_t count = 0;

    // TODO 1:
    // capacity명에 해당하는 메모리 동적 할당
    Student *students = malloc(capacity * sizeof(Student));

    // TODO 2:
    // malloc 실패 여부 검사
    if(students == NULL){
        printf("Allcation failed");
        return 1;
    }

    while (count < capacity) {

        Student temp;

        printf("Enter name and score: ");

        // 입력 코드는 제공
        if (scanf("%15s %3d", temp.name, &temp.score) != 2) {
            printf("Input failed\n");
            break;
        }

        if (temp.score < 0 || temp.score > 100) {
            printf("Invalid score\n");
            continue;
        }

        // TODO 3:
        // temp를 students[count]에 저장
        students[count] = temp;

        // TODO 4:
        // 저장 인원수 1 증가
        while(count < capacity){
            count++;
        }

        printf("count=%zu, capacity=%zu\n",
               count, capacity);
    }

    printf("\n===== Student List =====\n");

    for (size_t i = 0; i < count; i++) {
        printf("%s, %d\n",
               students[i].name,
               students[i].score);
    }

    printf("Student size: %zu\n", sizeof(Student));

    printf("Pointer size: %zu\n", sizeof(students));

    printf("Requested size: %zu\n", capacity * sizeof(Student));

    // TODO 5:
    // 동적으로 할당한 메모리 해제
    free(students);

    return 0;
}
