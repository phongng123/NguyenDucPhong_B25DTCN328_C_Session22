#include <stdio.h>
#include <string.h>
#include <stdlib.h>

typedef struct {
    int day, month, year;
} BirthDate;

typedef struct {
    char id[20];
    char fullName[50];
    BirthDate dob;
    char address[100];
    char phone[15];
} Student;

void inputStudent(Student *st) {
    fflush(stdin);
    printf("Nhap ma sinh vien: ");
    fgets(st->id, sizeof(st->id), stdin);
    st->id[strcspn(st->id, "\n")] = '\0';

    printf("Nhap ho ten: ");
    fgets(st->fullName, sizeof(st->fullName), stdin);
    st->fullName[strcspn(st->fullName, "\n")] = '\0';

    printf("Nhap ngay sinh (ngay thang nam): ");
    scanf("%d %d %d", &st->dob.day, &st->dob.month, &st->dob.year);
    getchar();

    printf("Nhap dia chi: ");
    fgets(st->address, sizeof(st->address), stdin);
    st->address[strcspn(st->address, "\n")] = '\0';

    printf("Nhap so dien thoai: ");
    fgets(st->phone, sizeof(st->phone), stdin);
    st->phone[strcspn(st->phone, "\n")] = '\0';
}

void displayOneStudent(Student st) {
    printf("Ma SV: %s\n", st.id);
    printf("Ho ten: %s\n", st.fullName);
    printf("Ngay sinh: %02d/%02d/%04d\n", st.dob.day, st.dob.month, st.dob.year);
    printf("Dia chi: %s\n", st.address);
    printf("Dien thoai: %s\n", st.phone);
}

void displayAllStudents(Student list[], int size) {
    if (size == 0) {
        printf("Danh sach rong!\n");
        return;
    }
    for (int i = 0; i < size; i++) {
        printf("\n=== Sinh vien %d ===\n", i + 1);
        displayOneStudent(list[i]);
    }
}

void addStudent(Student list[], int *size) {
    printf("\n--- Them sinh vien ---\n");
    inputStudent(&list[*size]);
    (*size)++;
    printf("Da them thanh cong!\n");
}

void deleteByID(Student list[], int *size) {
    char id[20];
    fflush(stdin);
    printf("Nhap ma sinh vien can xoa: ");
    fgets(id, sizeof(id), stdin);
    id[strcspn(id, "\n")] = '\0';

    for (int i = 0; i < *size; i++) {
        if (strcmp(list[i].id, id) == 0) {
            for (int j = i; j < *size - 1; j++)
                list[j] = list[j + 1];
            (*size)--;
            printf("Da xoa thanh cong!\n");
            return;
        }
    }
    printf("Khong tim thay sinh vien!\n");
}

void updateByID(Student list[], int size) {
    char id[20];
    fflush(stdin);
    printf("Nhap ma sinh vien can cap nhat: ");
    fgets(id, sizeof(id), stdin);
    id[strcspn(id, "\n")] = '\0';

    for (int i = 0; i < size; i++) {
        if (strcmp(list[i].id, id) == 0) {
            printf("\n--- Cap nhat thong tin ---\n");
            inputStudent(&list[i]);
            printf("Cap nhat thanh cong!\n");
            return;
        }
    }
    printf("Khong tim thay sinh vien!\n");
}

void sortByName(Student list[], int size) {
    for (int i = 0; i < size - 1; i++) {
        for (int j = i + 1; j < size; j++) {
            if (strcmp(list[i].fullName, list[j].fullName) > 0) {
                Student temp = list[i];
                list[i] = list[j];
                list[j] = temp;
            }
        }
    }
    printf("Da sap xep sinh vien theo ho ten (A -> Z)!\n");
}

void searchByID(Student list[], int size) {
    char id[20];
    fflush(stdin);
    printf("Nhap ma sinh vien can tim: ");
    fgets(id, sizeof(id), stdin);
    id[strcspn(id, "\n")] = '\0';

    for (int i = 0; i < size; i++) {
        if (strcmp(list[i].id, id) == 0) {
            printf("\n--- Tim thay ---\n");
            displayOneStudent(list[i]);
            return;
        }
    }
    printf("Khong tim thay sinh vien!\n");
}

int main() {
    Student list[100];
    int size = 0, choice;

    do {
        printf("\n========= MENU =========\n");
        printf("1. Nhap thong tin sinh vien\n");
        printf("2. Hien thi tat ca sinh vien\n");
        printf("3. Them sinh vien vao cuoi danh sach\n");
        printf("4. Xoa sinh vien theo ma\n");
        printf("5. Cap nhat sinh vien theo ma\n");
        printf("6. Sap xep sinh vien theo ho ten\n");
        printf("7. Tim kiem sinh vien theo ma\n");
        printf("8. Thoat\n");
        printf("Nhap lua chon: ");
        scanf("%d", &choice);
        getchar();

        switch (choice) {
            case 1:
                inputStudent(&list[size]);
                size++;
                break;
            case 2:
                displayAllStudents(list, size);
                break;
            case 3:
                addStudent(list, &size);
                break;
            case 4:
                deleteByID(list, &size);
                break;
            case 5:
                updateByID(list, size);
                break;
            case 6:
                sortByName(list, size);
                break;
            case 7:
                searchByID(list, size);
                break;
            case 8:
                printf("Thoat chuong trinh.\n");
                break;
            default:
                printf("Lua chon khong hop le!\n");
        }

    } while (choice != 8);

    return 0;
}
