#include <stdio.h>
#include <string.h>

struct Account
{
    int acc_no;
    char name[50];
    float balance;
};

struct Account accounts[100];
int count = 0;

void save()
{
    FILE *fp = fopen("bank.dat", "wb");

    if(fp == NULL)
    {
        printf("File error!\n");
        return;
    }

    fwrite(accounts, sizeof(struct Account), count, fp);
    fclose(fp);
}

void createAccount()
{
    if(count >= 100)
    {
        printf("Account limit reached!\n");
        return;
    }

    int i, number;

    printf("Enter Account Number: ");
    scanf("%d", &number);

    for(i = 0; i < count; i++)
    {
        if(accounts[i].acc_no == number)
        {
            printf("Account already exists!\n");
            return;
        }
    }

    accounts[count].acc_no = number;

    printf("Enter Account Holder Name: ");
    scanf(" %49[^\n]", accounts[count].name);

    printf("Enter Initial Balance: ");
    scanf("%f", &accounts[count].balance);

    if(accounts[count].balance < 0)
    {
        printf("Invalid balance!\n");
        return;
    }

    count++;
    save();

    printf("Account created successfully!\n");
}

int findAccount(int number)
{
    int i;

    for(i = 0; i < count; i++)
    {
        if(accounts[i].acc_no == number)
            return i;
    }

    return -1;
}

void deposit()
{
    int number, index;
    float amount;

    printf("Enter Account Number: ");
    scanf("%d", &number);

    index = findAccount(number);

    if(index == -1)
    {
        printf("Account not found!\n");
        return;
    }

    printf("Enter Deposit Amount: ");
    scanf("%f", &amount);

    if(amount <= 0)
    {
        printf("Invalid amount!\n");
        return;
    }

    accounts[index].balance += amount;
    save();

    printf("Deposit successful!\n");
    printf("Updated Balance: %.2f\n",
           accounts[index].balance);
}

void withdraw()
{
    int number, index;
    float amount;

    printf("Enter Account Number: ");
    scanf("%d", &number);

    index = findAccount(number);

    if(index == -1)
    {
        printf("Account not found!\n");
        return;
    }

    printf("Enter Withdrawal Amount: ");
    scanf("%f", &amount);

    if(amount <= 0)
    {
        printf("Invalid amount!\n");
        return;
    }

    if(amount > accounts[index].balance)
    {
        printf("Insufficient Balance!\n");
        return;
    }

    accounts[index].balance -= amount;
    save();

    printf("Withdrawal successful!\n");
    printf("Remaining Balance: %.2f\n",
           accounts[index].balance);
}

void balanceEnquiry()
{
    int number, index;

    printf("Enter Account Number: ");
    scanf("%d", &number);

    index = findAccount(number);

    if(index == -1)
    {
        printf("Account not found!\n");
        return;
    }

    printf("\nAccount Holder: %s\n",
           accounts[index].name);

    printf("Account Number: %d\n",
           accounts[index].acc_no);

    printf("Available Balance: %.2f\n",
           accounts[index].balance);
}

int main()
{
    int choice;

    FILE *fp = fopen("bank.dat", "rb");

    if(fp != NULL)
    {
        count = fread(accounts, sizeof(struct Account),
                      100, fp);
        fclose(fp);
    }

    do
    {
        printf("\n===== BANK MANAGEMENT SYSTEM =====\n");

        printf("1. Create Account\n");
        printf("2. Deposit Money\n");
        printf("3. Withdraw Money\n");
        printf("4. Balance Enquiry\n");
        printf("5. Exit\n");

        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch(choice)
        {
            case 1:
                createAccount();
                break;

            case 2:
                deposit();
                break;

            case 3:
                withdraw();
                break;

            case 4:
                balanceEnquiry();
                break;

            case 5:
                printf("Thank you for using our bank!\n");
                break;

            default:
                printf("Invalid choice!\n");
        }

    } while(choice != 5);

    return 0;
}