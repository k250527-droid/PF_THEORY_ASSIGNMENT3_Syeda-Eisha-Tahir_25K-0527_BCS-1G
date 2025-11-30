#include<stdio.h>

float calculateRepayment(float loan, float interestRate, int years, int currentYear){
	if (loan<=0 || years==0){
		return 0;
	}
	else{
		loan = loan + (loan * interestRate);
		float installment = loan / years;
		float remainingLoan = loan - installment;
		float futureRepayment = calculateRepayment(remainingLoan, interestRate, years-1, currentYear+1);
		return installment + futureRepayment;
	}
}

int main(){
	int years;
	float interestRate, loan;
	printf("Enter Loan: ");
	scanf("%f", &loan);
	printf("Enter interestRate: ");
	scanf("%f", &interestRate);
	printf("Enter years: ");
	scanf("%d", &years);
	float totalRepayment = calculateRepayment(loan, interestRate, years, 1);
	printf("Total repayment: %f", totalRepayment);
	return 0;
}
