#include <stdio.h>

int main() {
    int number1, number2;
    printf("두 정수를 입력하세요:");
    scanf("%d %d", &number1, &number2);

    if (number1 > 0) {
        if (number2 >0) {
            printf("%d, %d 두 숫자 모두 양수입니다.\n", number1, number2);
        }
        else {
            printf("%d만 양수입니다.\n", number1);
        }
    }
    else {
        printf("%d는 0이거나 음수입니다.\n", number1);
    }

    return 0;
}