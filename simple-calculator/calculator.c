#include <stdio.h>

int main(void)
{
    int choice;
    int num1;
    int num2;
    int result;

    while (1)
    {
        printf("Simple Calculator\n");
        printf("1) Add\n");
        printf("2) Subtract\n");
        printf("3) Multiply\n");
        printf("4) Divide\n");
        printf("0) Quit\n");

        printf("Choice: ");

        if (scanf("%d", &choice) != 1)
        {
            printf("Invalid input!\n");
            return (1);
        }

        if (choice == 0)
        {
            printf("Bye!\n");
            break;
        }

        if (choice < 1 || choice > 4)
        {
            printf("Invalid option!\n");
            continue;
        }

        printf("Enter first number: ");
        if (scanf("%d", &num1) != 1)
        {
            printf("Invalid input!\n");
            return (1);
        }

        printf("Enter second number: ");
        if (scanf("%d", &num2) != 1)
        {
            printf("Invalid input!\n");
            return (1);
        }

        switch (choice)
        {
            case 1:
                result = num1 + num2;
                printf("Result: %d\n", result);
                break;

            case 2:
                result = num1 - num2;
                printf("Result: %d\n", result);
                break;

            case 3:
                result = num1 * num2;
                printf("Result: %d\n", result);
                break;

            case 4:
                if (num2 == 0)
                {
                    printf("Error: Division by zero!\n");
                }
                else
                {
                    result = num1 / num2;
                    printf("Result: %d\n", result);
                }
                break;
        }
    }

    return (0);
}
