#include <stdio.h>
#include <stdbool.h>

int main(void)
{
    printf("P Q | P -> Q\n");
    printf("------------\n");

    // TODO 1:
    // 이중 for문을 이용해 P와 Q의
    // 모든 진릿값 조합을 생성한다.

    // TODO 2:
    // 조건명제의 결과를 bool 변수에 저장한다.

    // TODO 3:
    // P, Q, 조건명제의 진릿값을 출력한다.

    for(int p = 0; p <= 1; p++){
        for(int q = 0; q <= 1; q++){
            bool result = !p || q;

            printf("%d %d | %d\n", p, q, result);
        }
    }

    return 0;
}
