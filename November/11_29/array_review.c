#include <stdio.h>

int sum_array(const int *arr, int len){
    int sum = 0;
    for(int i = 0; i < len; i++){
        sum += arr[i];
    }
    return sum;
}

int main(){
    int arr[6] = {2, 4, 6, 8, 10, 12};

    printf("%d", sum_array(arr + 6, 0));
    
    return 0;
}
