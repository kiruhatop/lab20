/* 
Жигунов Кирилл Андреевич
П.И. 1-1
Структуры и записи
*/

#include <stdio.h>
int main(void) {
    FILE *f = fopen("numbers.txt", "r");
    if (f == NULL) {
        puts("Open error");
        return 1;
    }

    int x;
    int status;
    int count = 0;
    int max = 0;
    int have = 0;

    while ((status = fscanf(f, "%d", &x)) == 1) {
        if (x < -1000 || x > 1000 || count == 100) {
            puts("Range or size error");
            fclose(f);
            return 1;
        }

        if (!have || x > max) {
            max = x;
            have = 1;
        }
        count++;
    }

    int bad = (status != EOF || ferror(f));
    if (fclose(f) != 0) {
        bad = 1;
    }

    if (bad) {
        puts("Read error");
        return 1;
    }

    if (count == 0) {
        puts("No data");
    } else {
        printf("Max=%d\n", max);
    }
    return 0;
}