#include <stdio.h>

int main(void)
{
    FILE *fp = fopen("missing.txt", "r");

    if (fp == NULL) {
        printf("Open failed\n");
        return 1;
    }

    char line[64];
    char name[16];
    int score;

    size_t count = 0;
    size_t invalid = 0;

    while (fgets(line, sizeof(line), fp) != NULL) {

        int result = sscanf(line, "%15s %3d", name, &score);

        if (result == 2 && score >= 0 && score <= 100) {
            count++;
        }
        else {
            invalid++;
        }
    }

    // TODO 1: ferror를 이용하여 읽기 오류 확인

    // TODO 2: 읽기 오류가 없고 EOF에 도달했다면
    // "End of file" 출력
    if(ferror(fp)){
        printf("File read error\n");
    }
    else if(feof(fp)){
        printf("End of file\n");
    }

    printf("Valid: %zu\n", count);
    printf("Invalid: %zu\n", invalid);

    fclose(fp);

    return 0;
}
