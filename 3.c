#include<stdio.h>
#include<string.h>

struct employee{
	char employeeID[50];
	char employeeName[50];
	char designation[50];
	float salary;
};

void displayEmployees(struct employee s[], int n){
	printf("=====Displaying Employee's Data=====\n");
	int i;
	for (i=0; i<n; i++){
		printf("ID: %-15s | Name: %-15s | Designation: %-15s | Salary: %-10.2f\n", s[i].employeeID, s[i].employeeName, s[i].designation, s[i].salary);
	}
}

void findHighestSalary(struct employee s[], int n){
	float highest = s[0].salary;
	int i, h=0;
	for (i=0; i<n; i++){
		if (s[i].salary>highest){
			highest = s[i].salary;
			h=i;
		}
	}
	printf("\nDetails of Employee with Highest Salary\n");
	printf("ID: %-15s | Name: %-15s | Designation: %-15s | Salary: %-10.2f\n", s[h].employeeID, s[h].employeeName, s[h].designation, s[h].salary);
}

void searchEmployees(struct employee s[], int n){
	char id[50], name[50];
	int k=-1, l=-1, i;
	printf("\nEnter ID to search: ");
	scanf(" %[^\n]", id);
	printf("Enter Name to search: ");
	scanf(" %[^\n]", name);
	for (i=0; i<n; i++){
		if (strcmp(s[i].employeeID, id)==0){
			k=i;
			break;
		}
	}
	for (i=0; i<n; i++){
		if (strcmp(s[i].employeeName, name)==0){
			l=i;
			break;
		}
	}
	if (k==-1){
		printf("ID not found\n");
	}
	else{
		printf("Details of ID you searched: \n");
		printf("ID: %-15s | Name: %-15s | Designation: %-15s | Salary: %-10.2f\n", s[k].employeeID, s[k].employeeName, s[k].designation, s[k].salary);
	}
	if (l==-1){
		printf("Name not found\n");
	}
	else{
		printf("Details of Name you searched: \n");
		printf("ID: %-15s | Name: %-15s | Designation: %-15s | Salary: %-10.2f\n", s[l].employeeID, s[l].employeeName, s[l].designation, s[l].salary);
	}
}

void applyBonus(struct employee s[], int n, float threshold){
	int i;
	for (i=0; i<n; i++){
		if (s[i].salary<threshold){
			s[i].salary = s[i].salary + 0.1 * s[i].salary;
		}
	}
	printf("\nAfter applying bonus according to 50000 threshold: \n");
	displayEmployees(s, n);
}

int main(){
	struct employee s[50];
	float threshold = 50000;
	
	int n, i;
	printf("Enter number of employees: ");
	scanf("%d", &n);
	for (i=0; i<n; i++){
		printf("Enter Employee's ID: ");
		scanf(" %[^\n]", s[i].employeeID);
		printf("Enter Employee's Name: ");
		scanf(" %[^\n]", s[i].employeeName);
		printf("Enter Employee's designation: ");
		scanf(" %[^\n]", s[i].designation);
		printf("Enter Employee's salary: ");
		scanf("%f", &s[i].salary);
	}
	displayEmployees(s, n);
	findHighestSalary(s, n);
	searchEmployees(s, n);
	applyBonus(s, n, threshold);
	
	return 0;
}
