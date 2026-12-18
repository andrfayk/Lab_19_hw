#include <stdio.h>

#define M 5

typedef struct {
    char brand[40];
    char maker[40];
    float capacity;
    int year;
    int reg_day;
    int reg_month;
    int reg_year;
} truck;

int writefile(char *fname, truck *tr, int size);

int main() {
    truck tr[M];
    int size;

    printf("Введите количество грузовиков (от 1 до 5) > ");
    scanf("%d", &size);
    if (size < 1 || size > M) {
        printf("Количество грузовиков должно быть от 1 до 5\n");
        return 0;
    }

    for (int i = 0; i < size; i++) {
        printf("Грузовик %d: марка, производитель (через _), грузоподъёмность, год выпуска, дата регистрации ДД.ММ.ГГГГ\n", i + 1);
        scanf("%39s %39s %f %d %d.%d.%d", tr[i].brand, tr[i].maker, &tr[i].capacity, &tr[i].year,
              &tr[i].reg_day, &tr[i].reg_month, &tr[i].reg_year);
    }

    if (writefile("trucks.txt", tr, size) == 1)
        printf("Запись в файл trucks.txt выполнена\n");
    return 0;
}

// Вариант 15
int writefile(char *fname, truck *tr, int size) {
    FILE *out;
    if ((out = fopen(fname, "wt")) == NULL) {
        printf("Ошибка открытия файла для записи\n");
        return 0;
    }
    for (int i = 0; i < size; i++)
        fprintf(out, "Марка:%s ; Производитель:%s ; Грузоподъёмность:%.1f ; Год выпуска:%d ; Дата регистрации:%02d.%02d.%04d\n",
                tr[i].brand, tr[i].maker, tr[i].capacity, tr[i].year,
                tr[i].reg_day, tr[i].reg_month, tr[i].reg_year);
    fclose(out);
    return 1;
}
