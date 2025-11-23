#include<stdio.h>
#include<string.h>
#include<stdlib.h>

typedef struct {
	char name[50];
	int age;
	float grade;
}Student;

void importStudent(Student *newStudent, int *size){
	int n;
	
	printf("Nhap so hoc sinh: ");
	scanf("%d", &n);
	for(int i=0;i<n;i++){
		printf("Nhap hoc sinh thu %d\n", *size+1);
		
		fflush(stdin);
		
		printf("Nhap ten hoc sinh: ");
		fgets(newStudent[*size].name, sizeof(newStudent[*size].name), stdin);
		newStudent[*size].name[strcspn(newStudent[*size].name, "\n")] = '\0';
		
		printf("Nhap tuoi hoc sinh: ");
		scanf("%d", &newStudent[*size].age);
		
		fflush(stdin);
		
		printf("Nhap diem hoc sinh: ");
		scanf("%f", &newStudent[*size].grade);
		
		++(*size);
	}
}

void displayStudent(Student *newStudent, int *size){
	for(int i=0;i<*size;i++){
		printf("Ten cua hoc sinh: %s\n", newStudent[i].name);
		printf("Tuoi cua hoc sinh: %d\n", newStudent[i].age);
		printf("Diem cua hoc sinh: %.2f\n", newStudent[i].grade);
		printf("\n");
	}
}

void averageGrade(Student *newStudent, int *size){
	float sum =0;
	for(int i=0;i<*size;i++){
		sum += newStudent[i].grade;
	}
	float averageGrade = sum / *size;
	printf("Diem trung binh cua hoc sinh la: %.2f", averageGrade);
}

int main(){
	int choice;
	int size = 0;
	
	Student newStudent[100];
	
	do{
		printf("\n*************MENU**************");
		printf("\n1. Nhap thong tin hoc sinh");
		printf("\n2. Hien thi thong tin hoc sinh");
		printf("\n3. Tinh diem trung binh cua tat ca hoc sinh");
		printf("\n4. Thoat");
		printf("\n*******************************");
		
		printf("\nNhap lua chon cua ban: ");
		scanf("%d", &choice);
		
		switch(choice){
			case 1:
				importStudent(newStudent, &size);
				break;
			case 2:
				displayStudent(newStudent, &size);
				break;
			case 3:
				averageGrade(newStudent, &size);
				break;
			case 4:
				printf("Thoat chuong trinh");
				break;
			default:
				printf("Khong co lua chon ban da chon!! Vui long chon lai");
		}
	}while(choice != 4);
	
}
