#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct Dish {
    int id;
    char name[50];
    float price;
};

void printMenu(struct Dish menu[], int n) {
    printf("\nDanh sach mon an:\n");
    for (int i = 0; i < n; i++) {
        printf("%d. id: %d, name: %s, price: %.2f\n", i + 1, menu[i].id, menu[i].name, menu[i].price);
    }
}

void addDish(struct Dish menu[], int *n) {
    int pos;
    if (*n >= 100) {
        printf("Menu da day!\n");
        return;
    }
    printf("Nhap vi tri chen (0-%d): ", *n);
    scanf("%d", &pos);
    if (pos < 0 || pos > *n) {
        printf("Vi tri khong hop le!\n");
        return;
    }
    struct Dish newDish;
    printf("Nhap id: ");
    scanf("%d", &newDish.id);
    getchar();
    printf("Nhap ten: ");
    fgets(newDish.name, sizeof(newDish.name), stdin);
    newDish.name[strcspn(newDish.name, "\n")] = '\0';
    printf("Nhap gia: ");
    scanf("%f", &newDish.price);

    for (int i = *n; i > pos; i--) {
        menu[i] = menu[i-1];
    }
    menu[pos] = newDish;
    (*n)++;
}

void editDish(struct Dish menu[], int n) {
    int pos;
    printf("Nhap vi tri can sua (0-%d): ", n-1);
    scanf("%d", &pos);
    if (pos < 0 || pos >= n) {
        printf("Vi tri khong hop le!\n");
        return;
    }
    printf("Nhap id moi: ");
    scanf("%d", &menu[pos].id);
    getchar();
    printf("Nhap ten moi: ");
    fgets(menu[pos].name, sizeof(menu[pos].name), stdin);
    menu[pos].name[strcspn(menu[pos].name, "\n")] = '\0';
    printf("Nhap gia moi: ");
    scanf("%f", &menu[pos].price);
}

void deleteDish(struct Dish menu[], int *n) {
    int pos;
    printf("Nhap vi tri can xoa (0-%d): ", *n-1);
    scanf("%d", &pos);
    if (pos < 0 || pos >= *n) {
        printf("Vi tri khong hop le!\n");
        return;
    }
    for (int i = pos; i < *n - 1; i++) {
        menu[i] = menu[i+1];
    }
    (*n)--;
}

void sortMenu(struct Dish menu[], int n, int isAscending) {
    for (int i = 0; i < n - 1; i++) {
        for (int j = i + 1; j < n; j++) {
            if ((isAscending && menu[i].price > menu[j].price) ||
                (!isAscending && menu[i].price < menu[j].price)) {
                struct Dish temp = menu[i];
                menu[i] = menu[j];
                menu[j] = temp;
            }
        }
    }
}

void searchByNameLinear(struct Dish menu[], int n) {
    char search[50];
    getchar();
    printf("Nhap ten mon can tim: ");
    fgets(search, sizeof(search), stdin);
    search[strcspn(search, "\n")] = '\0';
    int found = 0;
    for (int i = 0; i < n; i++) {
        if (strcmp(menu[i].name, search) == 0) {
            printf("Tim thay o vi tri %d: id=%d, name=%s, price=%.2f\n", i, menu[i].id, menu[i].name, menu[i].price);
            found = 1;
        }
    }
    if (!found) printf("Khong tim thay!\n");
}

void sortMenuName(struct Dish menu[], int n) {
    for (int i = 0; i < n-1; i++) {
        for (int j = i+1; j < n; j++) {
            if (strcmp(menu[i].name, menu[j].name) > 0) {
                struct Dish temp = menu[i];
                menu[i] = menu[j];
                menu[j] = temp;
            }
        }
    }
}
void searchByNameBinary(struct Dish menu[], int n) {
    char search[50];
    getchar();
    printf("Nhap ten mon can tim: ");
    fgets(search, sizeof(search), stdin);
    search[strcspn(search, "\n")] = '\0';

    sortMenuName(menu, n);

    int left = 0, right = n-1, found = 0;
    while (left <= right) {
        int mid = (left + right) / 2;
        int cmp = strcmp(menu[mid].name, search);
        if (cmp == 0) {
            printf("Tim thay o vi tri %d: id=%d, name=%s, price=%.2f\n", mid, menu[mid].id, menu[mid].name, menu[mid].price);
            found = 1;
            break;
        }
        if (cmp < 0) left = mid + 1; else right = mid - 1;
    }
    if (!found) printf("Khong tim thay!\n");
}

int main() {
    struct Dish menu[100] = {
        {1, "Com tam", 30000},
        {2, "Pho bo", 40000},
        {3, "Bun thit nuong", 35000},
        {4, "Hu tieu", 32000},
        {5, "Mi Quang", 45000}
    };
    int n = 5;
    int chon, sub;

    while (1) {
        printf("\n=== MENU ===\n");
        printf("1. In danh sach mon an\n");
        printf("2. Them mon an vao vi tri chi dinh\n");
        printf("3. Sua mon an o vi tri chi dinh\n");
        printf("4. Xoa mon an o vi tri chi dinh\n");
        printf("5. Sap xep theo gia\n");
        printf("6. Tim kiem theo ten\n");
        printf("7. Thoat\n");
        printf("Chon chuc nang: ");
        scanf("%d", &chon);

        switch (chon) {
            case 1: printMenu(menu, n); break;
            case 2: addDish(menu, &n); break;
            case 3: editDish(menu, n); break;
            case 4: deleteDish(menu, &n); break;
            case 5:
                printf("a. Giam dan theo gia\nb. Tang dan theo gia\nChon a(1) hoac b(2): ");
                scanf("%d", &sub);
                sortMenu(menu, n, sub == 2);
                printf("Da sap xep xong!\n");
                break;
            case 6:
                printf("a. Tuyen tinh\nb. Nhi phan\nChon a(1) hoac b(2): ");
                scanf("%d", &sub);
                if (sub == 1) searchByNameLinear(menu, n);
                else searchByNameBinary(menu, n);
                break;
            case 7:
                printf("Tam biet!\n");
                exit(0);
            default:
                printf("Lua chon khong hop le!\n");
        }
    }
    return 0;
}
