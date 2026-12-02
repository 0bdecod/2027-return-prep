#include <stdio.h>
#include <string.h>
#include <stdbool.h>

void print_bytes(const char *buf, size_t size)
{
    // TODO 1:
    // 배열 전체를 반복문으로 순회한다.
    // TODO 2:
    // 각 인덱스와 값을 16진수로 출력한다.
    for(size_t i = 0; i < size; i++){
        printf("[%zu] : 0x%02X\n", i, (unsigned int)(unsigned char)buf[i]);
    }
}

int main(void)
{
    char name[8] = {0};

    printf("Enter your name: ");

    // TODO 3:
    // fgets로 입력받고 성공 여부를 검사한다.

    bool p = (fgets(name, sizeof(name), stdin) != NULL);

    if(!p){
        printf("Input failed\n");
        return 1;
    }

    // TODO 4:
    // 개행 제거 전 문자열 길이 출력
    printf("Length before: %zu\n", strlen(name));

    // TODO 5:
    // print_bytes를 호출하여 버퍼 전체 출력
    print_bytes(name, sizeof(name));

    // TODO 6:
    // strchr를 이용하여 개행 문자 제거
    bool has_newline = false;
    char *newline = strchr(name, '\n');

    if(newline != NULL){
        *newline = '\0';
        has_newline = true;
    }

    bool q = (strlen(name) > 0 && has_newline);

    // TODO 7:
    // 개행 제거 후 문자열 길이 출력
    printf("Length after: %zu\n", strlen(name));

    // TODO 8:
    // print_bytes를 다시 호출
    print_bytes(name, sizeof(name));\

    bool implication = (!p || q);
    printf("implication: %d\n", implication);
    

    bool accepted = (p && q);
    printf("accepted: %d\n", accepted);
    return 0;
}
