#include <stdio.h>
#include <stdbool.h>

int main(void)
{
    printf("P Q | L1 R1 | L2 R2\n");

    for (int p = 0; p <= 1; p++) {
        for (int q = 0; q <= 1; q++) {

            // TODO 1: 첫 번째 법칙의 좌변
            bool left1 = false;
            left1 = !(p && q);

            // TODO 2: 첫 번째 법칙의 우변
            bool right1 = false;
            right1 = !p || !q;

            // TODO 3: 두 번째 법칙의 좌변
            bool left2 = false;
            left2 = !(p || q);

            // TODO 4: 두 번째 법칙의 우변
            bool right2 = false;
            right2 = !p && !q;

            printf("%d %d | %d  %d | %d  %d\n",
                   p, q,
                   left1, right1,
                   left2, right2);
        }
    }

    return 0;
}
