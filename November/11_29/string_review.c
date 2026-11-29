#include <stdio.h>
#include <string.h>

int main(){
    char name[8] = {0};
    printf("Enter your name: ");
    if(fgets(name, sizeof(name), stdin) == NULL){
        printf("Input Failed");
        return 1;
    }

    size_t before = strlen(name);

    char *newline = strchr(name, '\n');

    int cnt = 0;
    if(newline != NULL){
        *newline = '\0';
        cnt++;
    }

    size_t after = strlen(name);

    printf("Length before: %zu\n", before);
    printf("Length after: %zu\n", after);
    printf("Buffer size: %d\n", sizeof(name));
    printf("Newline removed: %d\n", cnt); //?
    printf("Name: %s", name);
    
    return 0;
}
