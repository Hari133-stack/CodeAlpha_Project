#include <stdio.h>
#include <string.h>

struct Student
{
    int id;
    char name[50];
    char department[30];
};

int main()
{
    struct Student s[100];
    int n = 0, choice, id, i, found;

    FILE *fp;

    fp = fopen("students.dat", "rb");

    if(fp != NULL)
    {
        n = fread(s, sizeof(struct Student), 100, fp);
        fclose(fp);
    }

    do
    {
        printf("\n===== STUDENT MANAGEMENT =====\n");
        printf("1. Add Student\n");
        printf("2. Display Students\n");
        printf("3. Update Student\n");
        printf("4. Delete Student\n");
        printf("5. Exit\n");

        printf("Enter choice: ");
        scanf("%d", &choice);

        switch(choice)
        {
            case 1:
                if(n >= 100)
                {
                    printf("Student limit reached!\n");
                    break;
                }

                printf("Enter ID: ");
                scanf("%d", &s[n].id);

                printf("Enter Name: ");
                scanf(" %49[^\n]", s[n].name);

                printf("Enter Department: ");
                scanf(" %29[^\n]", s[n].department);

                found = 0;

                for(i = 0; i < n; i++)
                {
                    if(s[i].id == s[n].id)
                        found = 1;
                }

                if(found)
                {
                    printf("Student ID already exists!\n");
                    break;
                }

                n++;

                fp = fopen("students.dat", "wb");
                fwrite(s, sizeof(struct Student), n, fp);
                fclose(fp);

                printf("Student added successfully!\n");
                break;

            case 2:
                if(n == 0)
                {
                    printf("No student records found.\n");
                    break;
                }

                for(i = 0; i < n; i++)
                {
                    printf("\nID: %d\n", s[i].id);
                    printf("Name: %s\n", s[i].name);
                    printf("Department: %s\n",
                           s[i].department);
                }
                break;

            case 3:
                printf("Enter student ID to update: ");
                scanf("%d", &id);

                found = 0;

                for(i = 0; i < n; i++)
                {
                    if(s[i].id == id)
                    {
                        printf("Enter new name: ");
                        scanf(" %49[^\n]", s[i].name);

                        printf("Enter new department: ");
                        scanf(" %29[^\n]", s[i].department);

                        found = 1;
                        break;
                    }
                }

                if(found)
                {
                    fp = fopen("students.dat", "wb");
                    fwrite(s, sizeof(struct Student), n, fp);
                    fclose(fp);
                    printf("Record updated!\n");
                }
                else
                    printf("Student not found!\n");

                break;

            case 4:
                printf("Enter student ID to delete: ");
                scanf("%d", &id);

                found = 0;

                for(i = 0; i < n; i++)
                {
                    if(s[i].id == id)
                    {
                        found = 1;

                        for(int j = i; j < n - 1; j++)
                            s[j] = s[j + 1];

                        n--;
                        break;
                    }
                }

                if(found)
                {
                    fp = fopen("students.dat", "wb");

                    if(fp != NULL)
                    {
                        fwrite(s, sizeof(struct Student), n, fp);
                        fclose(fp);
                        printf("Record deleted!\n");
                    }
                }
                else
                    printf("Student not found!\n");

                break;

            case 5:
                printf("Exiting program...\n");
                break;

            default:
                printf("Invalid choice!\n");
        }

    } while(choice != 5);

    return 0;
}