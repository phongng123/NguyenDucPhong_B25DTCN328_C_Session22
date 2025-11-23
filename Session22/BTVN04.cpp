#include <stdio.h>
#include <string.h>
#include <stdlib.h>

typedef struct {
    int day;
    int month;
    int year;
} Date;

typedef struct {
    char orderID[20];
    char customerName[50];
    Date orderDate;
    double totalPrice;
    char status[20];
} Order;

void inputOrder(Order *orders, int *size) {
    fflush(stdin);

    printf("Nhap ma don hang: ");
    fgets(orders[*size].orderID, sizeof(orders[*size].orderID), stdin);
    orders[*size].orderID[strcspn(orders[*size].orderID, "\n")] = '\0';

    printf("Nhap ten khach hang: ");
    fgets(orders[*size].customerName, sizeof(orders[*size].customerName), stdin);
    orders[*size].customerName[strcspn(orders[*size].customerName, "\n")] = '\0';

    printf("Nhap ngay dat hang (dd mm yyyy): ");
    scanf("%d %d %d", &orders[*size].orderDate.day, 
                      &orders[*size].orderDate.month,
                      &orders[*size].orderDate.year);

    printf("Nhap tong tien: ");
    scanf("%lf", &orders[*size].totalPrice);

    fflush(stdin);
    printf("Nhap trang thai (Dang xu ly / Da giao / Huy): ");
    fgets(orders[*size].status, sizeof(orders[*size].status), stdin);
    orders[*size].status[strcspn(orders[*size].status, "\n")] = '\0';

    (*size)++;
    printf("==> Them don hang thanh cong!\n");
}

void showOrders(Order *orders, int size) {
    if (size == 0) {
        printf("Danh sach don hang rong!\n");
        return;
    }

    for (int i = 0; i < size; i++) {
        printf("\n--- Don hang %d ---\n", i + 1);
        printf("Ma don hang: %s\n", orders[i].orderID);
        printf("Ten khach hang: %s\n", orders[i].customerName);
        printf("Ngay dat hang: %02d/%02d/%04d\n",
               orders[i].orderDate.day,
               orders[i].orderDate.month,
               orders[i].orderDate.year);
        printf("Tong tien: %.2lf\n", orders[i].totalPrice);
        printf("Trang thai: %s\n", orders[i].status);
    }
}

void updateStatus(Order *orders, int size) {
    char id[20];
    fflush(stdin);

    printf("Nhap ma don hang can cap nhat: ");
    fgets(id, sizeof(id), stdin);
    id[strcspn(id, "\n")] = '\0';

    for (int i = 0; i < size; i++) {
        if (strcmp(orders[i].orderID, id) == 0) {
            printf("Nhap trang thai moi: ");
            fgets(orders[i].status, sizeof(orders[i].status), stdin);
            orders[i].status[strcspn(orders[i].status, "\n")] = '\0';
            printf("==> Cap nhat thanh cong!\n");
            return;
        }
    }

    printf("Khong tim thay don hang!\n");
}

void deleteOrder(Order *orders, int *size) {
    char id[20];
    fflush(stdin);

    printf("Nhap ma don hang can xoa: ");
    fgets(id, sizeof(id), stdin);
    id[strcspn(id, "\n")] = '\0';

    for (int i = 0; i < *size; i++) {
        if (strcmp(orders[i].orderID, id) == 0) {
            for (int j = i; j < *size - 1; j++) {
                orders[j] = orders[j + 1];
            }
            (*size)--;
            printf("==> Xoa thanh cong!\n");
            return;
        }
    }

    printf("Khong tim thay don hang!\n");
}

void sortOrders(Order *orders, int size) {
    for (int i = 0; i < size - 1; i++) {
        for (int j = i + 1; j < size; j++) {
            if (orders[i].totalPrice > orders[j].totalPrice) {
                Order temp = orders[i];
                orders[i] = orders[j];
                orders[j] = temp;
            }
        }
    }
    printf("==> Sap xep tang dan theo tong tien!\n");
}

void searchOrder(Order *orders, int size) {
    char id[20];
    fflush(stdin);

    printf("Nhap ma don hang can tim: ");
    fgets(id, sizeof(id), stdin);
    id[strcspn(id, "\n")] = '\0';

    for (int i = 0; i < size; i++) {
        if (strcmp(orders[i].orderID, id) == 0) {
            printf("\n==> Tim thay don hang!\n");
            printf("Ma: %s\n", orders[i].orderID);
            printf("Ten KH: %s\n", orders[i].customerName);
            printf("Ngay: %02d/%02d/%04d\n",
                    orders[i].orderDate.day,
                    orders[i].orderDate.month,
                    orders[i].orderDate.year);
            printf("Tong tien: %.2lf\n", orders[i].totalPrice);
            printf("Trang thai: %s\n", orders[i].status);
            return;
        }
    }

    printf("Khong tim thay don hang!\n");
}

int main() {
    Order orders[100];
    int size = 0;
    int choice;

    do {
        printf("\n===== MENU QUAN LY DON HANG =====");
        printf("\n1. Nhap thong tin don hang");
        printf("\n2. Hien thi tat ca don hang");
        printf("\n3. Cap nhat trang thai don hang");
        printf("\n4. Xoa don hang theo ma");
        printf("\n5. Sap xep don hang theo tong tien");
        printf("\n6. Tim kiem don hang theo ma");
        printf("\n7. Thoat");
        printf("\n=================================");
        printf("\nNhap lua chon: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
				inputOrder(orders, &size);
				break;
            case 2:
				showOrders(orders, size); 
				break;
            case 3: 
				updateStatus(orders, size); 
				break;
            case 4: 
				deleteOrder(orders, &size); 
				break;
            case 5: 
				sortOrders(orders, size); 
				break;
            case 6: 
				searchOrder(orders, size); 
				break;
            case 7: 
				printf("Thoat chuong trinh.\n"); 
				break;
            default: 
				printf("Lua chon khong hop le!\n");
        }

    } while (choice != 7);

    return 0;
}
