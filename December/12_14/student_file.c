#include <stdio.h>

int main(void)
{
    // TODO 1: students.txt를 읽기 모드로 열기
    FILE *fp = fopen("student.txt", "r");

    // TODO 2: 파일 열기 실패 검사'
    if(fp == NULL){
        printf("Failed to Open\n");
        return 1;
    }

    char line[64];
    char name[16];
    int score;
    int sum = 0;

    size_t count = 0;

    // TODO 3: fgets를 사용하여 파일 끝까지 읽기
    while (fgets(line, sizeof(line), fp) != NULL) {

        // TODO 4: sscanf로 이름과 점수 분리
        int result = sscanf(line, "%15s %3d", name, &score);

        if (result == 2 && score >= 0 && score <= 100) {
            printf("Name: %s, Score: %d\n", name, score);

            count++;
            sum += score;
        }
    }

    printf("Total students: %zu\n", count);
    
    if (count > 0) {
        printf("%.2f", (double)sum / count);
    } 

    // TODO 5: 파일 닫기
    fclose(fp);

    return 0;
}
