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

    Student *students =
        malloc(capacity * sizeof(Student));

    if (students == NULL) {
        printf("Allocation failed\n");
        return 1;
    }

    while (count < 5) {

        Student temp;

        printf("Enter name and score: ");

        if (scanf("%15s %3d",
                  temp.name, &temp.score) != 2) {
            printf("Input failed\n");
            break;
        }

        if (temp.score < 0 || temp.score > 100) {
            printf("Invalid score\n");
            continue;
        }

        if (count == capacity) {

            // TODO 1:
            // 새로운 용량을 기존 용량의 2배로 계산
            size_t new_capacity = 2 * capacity;

            // TODO 2:
            // realloc의 반환값을 임시 포인터로 받기
            Student *new_students = realloc(students, new_capacity * sizeof(Student));

            // TODO 3:
            // 재할당 실패 여부 검사
            // 실패하면 메시지 출력 후 break
            if(new_students == NULL){
                printf("Allcation failed.");
                break;
            }

            // TODO 4:
            // students 포인터 갱신
            students = new_students;

            // TODO 5:
            // capacity 갱신
            capacity = new_capacity;

            printf("Capacity expanded: %zu\n",
                   capacity);
        }

        students[count] = temp;
        count++;

        //break point
        printf("count=%zu, capacity=%zu\n",
               count, capacity);
    }

    printf("\n===== Student List =====\n");

    for (size_t i = 0; i < count; i++) {
        printf("%s, %d\n",
               students[i].name,
               students[i].score);
    }

    printf("Final count: %zu\n", count);
    printf("Final capacity: %zu\n", capacity);

    free(students);

    return 0;
}
