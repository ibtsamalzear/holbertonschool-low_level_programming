
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/**
 * get_first_char - gets the first key character
 * @username: the username
 * @codex: the character set
 *
 * Return: the first key character
 */
char get_first_char(char *username, char *codex)
{
	int len;

	len = strlen(username);
	return (codex[(len ^ 59) & 63]);
}

/**
 * get_second_char - gets the second key character
 * @username: the username
 * @codex: the character set
 *
 * Return: the second key character
 */
char get_second_char(char *username, char *codex)
{
	int i, sum;

	sum = 0;
	for (i = 0; username[i] != '\0'; i++)
		sum += username[i];

	return (codex[(sum ^ 79) & 63]);
}

/**
 * get_third_char - gets the third key character
 * @username: the username
 * @codex: the character set
 *
 * Return: the third key character
 */
char get_third_char(char *username, char *codex)
{
	int i, product;

	product = 1;
	for (i = 0; username[i] != '\0'; i++)
		product *= username[i];

	return (codex[(product ^ 85) & 63]);
}

/**
 * get_fourth_char - gets the fourth key character
 * @username: the username
 * @codex: the character set
 *
 * Return: the fourth key character
 */
char get_fourth_char(char *username, char *codex)
{
	int i, max;

	max = 0;
	for (i = 0; username[i] != '\0'; i++)
	{
		if (username[i] > max)
			max = username[i];
	}

	srand(max ^ 14);
	return (codex[rand() & 63]);
}

/**
 * get_fifth_char - gets the fifth key character
 * @username: the username
 * @codex: the character set
 *
 * Return: the fifth key character
 */
char get_fifth_char(char *username, char *codex)
{
	int i, sum;

	sum = 0;
	for (i = 0; username[i] != '\0'; i++)
		sum += username[i] * username[i];

	return (codex[(sum ^ 239) & 63]);
}

/**
 * get_sixth_char - gets the sixth key character
 * @username: the username
 * @codex: the character set
 *
 * Return: the sixth key character
 */
char get_sixth_char(char *username, char *codex)
{
	int i, value;

	for (i = 0; i < username[0]; i++)
		value = rand();

	return (codex[(value ^ 229) & 63]);
}

/**
 * main - generates a key for crackme5
 * @argc: number of command-line arguments
 * @argv: array of command-line arguments
 *
 * Return: 0 on success, 1 on failure
 */
int main(int argc, char *argv[])
{
	char password[7];
	char *codex;

	if (argc != 2)
		return (1);

	codex = "A-CHRDw87lNS0E9B2TibgpnMVys5XzvtOGJcYLU+4mjW6fxqZeF3Qa1rPhdKIouk";

	password[0] = get_first_char(argv[1], codex);
	password[1] = get_second_char(argv[1], codex);
	password[2] = get_third_char(argv[1], codex);
	password[3] = get_fourth_char(argv[1], codex);
	password[4] = get_fifth_char(argv[1], codex);
	password[5] = get_sixth_char(argv[1], codex);
	password[6] = '\0';

	printf("%s", password);
	return (0);
}
