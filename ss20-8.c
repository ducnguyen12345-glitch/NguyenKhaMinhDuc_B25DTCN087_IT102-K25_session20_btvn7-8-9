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
    int pos;

    struct Student newStudent;

    printf("Danh sach sinh vien ban dau:\n");
    for (int i = 0; i < currentCount; i++) {
        printStudent(students[i]);
    }

    printf("Nhap vi tri (tu 0 den %d) can chen sinh vien: ", currentCount);
    scanf("%d", &pos);

    if (pos < 0 || pos > currentCount || currentCount >= 50) {
        printf("Vi tri chen khong hop le hoac danh sach da day!\n");
        return 0;
    }

    printf("Nhap thong tin sinh vien moi:\n");
    printf("ID: ");
    scanf("%d", &newStudent.id);

    getchar(); 
    printf("Name: ");
    fgets(newStudent.name, 50, stdin);
    newStudent.name[strcspn(newStudent.name, "\n")] = '\0'; 

    printf("Age: ");
    scanf("%d", &newStudent.age);
	getchar(); 
	
    printf("Phone Number: ");
    fgets(newStudent.phoneNumber, 15, stdin);
    newStudent.phoneNumber[strcspn(newStudent.phoneNumber, "\n")] = '\0'; 

    for (int i = currentCount; i > pos; i--) {
        students[i] = students[i - 1];
    }
    
    students[pos] = newStudent;
    currentCount++;

    printf("\nDanh sach sinh vien sau khi chen:\n");
    for (int i = 0; i < currentCount; i++) {
        printStudent(students[i]);
    }

    return 0;
}
