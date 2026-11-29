#include <stdio.h>

/**
 * print_menu - displays the calculator menu
 */
void print_menu(void)
{
    printf("Simple Calculator\n");
    printf("1) Add\n");
    printf("2) Subtract\n");
    printf("3) Multiply\n");
    printf("4) Divide\n");
    printf("0) Quit\n");
}

/**
 * clear_input_buffer - clears the remaining characters from input
 */
void clear_input_buffer(void)
{
    int c;

    while ((c = getchar()) != '\n' && c != EOF)
    {
    }
}

/**
 * calculate_operation - performs the selected arithmetic operation
 * @choice: the operation selected by the user
 * @num1: the first number
 * @num2: the second number
 */
void calculate_operation(int choice, int num1, int num2)
{
    int result;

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
                printf("Error: division by zero\n");
            }
            else
            {
                printf("Result: %.10g\n", (double) num1 / num2);
            }
            break;
    }
}

/**
 * main - runs the simple calculator
 *
 * Return: 0 on success
 */
int main(void)
{
    int choice;
    int num1;
    int num2;

    while (1)
    {
        print_menu();
        printf("Choice: ");

        if (scanf("%d", &choice) != 1)
        {
            if (feof(stdin))
                return (0);
            clear_input_buffer();
            printf("Invalid choice\n");
            continue;
        }

        if (choice == 0)
        {
            printf("Bye!\n");
            break;
        }

        if (choice < 1 || choice > 4)
        {
            printf("Invalid choice\n");
            continue;
        }

        printf("A: ");
        while (scanf("%d", &num1) != 1)
        {
            if (feof(stdin))
                return (0);
            clear_input_buffer();
            printf("Invalid number\n");
            printf("A: ");
        }

        printf("B: ");
        while (scanf("%d", &num2) != 1)
        {
            if (feof(stdin))
                return (0);
            clear_input_buffer();
            printf("Invalid number\n");
            printf("B: ");
        }

        calculate_operation(choice, num1, num2);
    }

    return (0);
}
