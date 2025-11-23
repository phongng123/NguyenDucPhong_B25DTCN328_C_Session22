#include<stdio.h>
#include<string.h>
#include<stdlib.h>

typedef struct {
	char name[50];
	char phoneNumber[15];
	char email[50];
}Contact;

void importContact(Contact *newContact, int *size){
	int n;
	printf("Nhap so lien he moi: ");
	scanf("%d", &n);
	
	for(int i=0;i<n;i++){
		printf("Nhap lien he thu %d\n", *size + 1);
		
		fflush(stdin);
		
		printf("Nhap ten: ");
		fgets(newContact[*size].name, sizeof(newContact[*size].name), stdin);
		newContact[*size].name[strcspn(newContact[*size].name, "\n")] = '\0';
				
		printf("Nhap so dien thoai: ");
		fgets(newContact[*size].phoneNumber, sizeof(newContact[*size].phoneNumber), stdin);
		newContact[*size].phoneNumber[strcspn(newContact[*size].phoneNumber, "\n")] = '\0';
		
		printf("Nhap email: ");
		fgets(newContact[*size].email, sizeof(newContact[*size].email), stdin);
		newContact[*size].email[strcspn(newContact[*size].email, "\n")] = '\0';
		
		++(*size);
	}
}

void displayContact (Contact *newContact, int *size){
	for(int i=0;i<*size;i++){
		printf("Ten lien he: %s\n", newContact[i].name);
		printf("So dien thoai: %s\n", newContact[i].phoneNumber);
		printf("Email: %s\n", newContact[i].email);
		
		printf("\n");
	}
}

void searchByName(Contact *newContact, int size) {
    char key[50];
    fflush(stdin);
    printf("Nhap ten can tim: ");
    fgets(key, sizeof(key), stdin);
    key[strcspn(key, "\n")] = '\0';

    int found = 0;

    for(int i = 0; i < size; i++) {
        if(strcmp(newContact[i].name, key) == 0) {
            printf("\n--- Tim thay lien he ---\n");
            printf("Ten: %s\n", newContact[i].name);
            printf("So dien thoai: %s\n", newContact[i].phoneNumber);
            printf("Email: %s\n", newContact[i].email);
            found = 1;
        }
    }

    if(!found)
        printf("Khong tim thay ten trong danh ba!\n");
}


void deleteByName(Contact *newContact, int *size) {
    char key[50];
    fflush(stdin);
    printf("Nhap ten can xoa: ");
    fgets(key, sizeof(key), stdin);
    key[strcspn(key, "\n")] = '\0';

    int found = 0;

    for(int i = 0; i < *size; i++) {
        if(strcmp(newContact[i].name, key) == 0) {
            found = 1;

            for(int j = i; j < *size - 1; j++) {
                newContact[j] = newContact[j + 1];
            }

            (*size)--;
            printf("Da xoa lien he thanh cong!\n");
            return;
        }
    }

    if(!found)
        printf("Khong tim thay ten de xoa!\n");
}


int main(){
	int choice;
	int size = 0;
	
	Contact newContact[100];
	
	do{
		printf("\n************MENU*************");
		printf("\n1. Them lien he moi");
		printf("\n2. Hien thi tat ca lien he");
		printf("\n3. Tim kiem theo ten");
		printf("\n4. Xoa lien he theo ten");
		printf("\n5. Thoat");
		printf("\n*****************************");
		
		printf("\nNhap lua chon cua ban: ");
		scanf("%d", &choice);
		
		switch(choice){
			case 1:
				importContact(newContact, &size);
				break;
			case 2:
				displayContact(newContact, &size);
				break;
			case 3:
				searchByName(newContact, size);
				break;
			case 4:
				deleteByName(newContact, &size);
				break;
			case 5:
				printf("Thoat chuong trinh");
				break;
			default:
				printf("Khong co lua chon ban chon!!! Vui long chon lai");
		}
	}while(choice != 5);
}
