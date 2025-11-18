#include <stdio.h>
#include <string.h>

struct Student {
    int id;
    char name[50];
    int age;
    char phoneNumber[15];
};

void printStudent(struct Student s) {
    printf("ID: %d\n", s.id);
    printf("Name: %s\n", s.name);
    printf("Age: %d\n", s.age);
    printf("Phone Number: %s\n", s.phoneNumber);
    printf("----------------------\n");
}

int main() {
    struct Student students[50] = {
        {1, "Nguyen Van A", 20, "0901234567"},
        {2, "Tran Thi B", 21, "0907654321"},
        {3, "Le Van C", 19, "0912345678"},
        {4, "Pham Thi D", 22, "0923456789"},
        {5, "Hoang Van E", 20, "0938765432"}
    };
    int currentCount = 5;
    int idDelete, found = 0;

    printf("Nhap id sinh vien can xoa: ");
    scanf("%d", &idDelete);

    
    for(int i = 0; i < currentCount; i++) {
        if(students[i].id == idDelete) {
            found = 1;
            // D?i các ph?n t? phía sau lên
            for(int j = i; j < currentCount - 1; j++) {
                students[j] = students[j + 1];
            }
            currentCount--;
            printf("Da xoa sinh vien co id = %d.\n", idDelete);
            break;
        }
    }
    if(!found) {
        printf("Khong tim thay sinh vien co id = %d.\n", idDelete);
    }

    printf("\nDanh sach sinh vien sau khi xoa:\n");
    for(int i = 0; i < currentCount; i++) {
        printStudent(students[i]);
    }

    return 0;
}
