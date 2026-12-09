
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/**
 * generate_first_three - generates the first three key characters
 * @username: the username
 * @codex: the character set
 * @password: the password buffer
 */
void generate_first_three(char *username, char *codex, char *password)
{
	int i, len, sum, product;

	len = strlen(username);
	password[0] = codex[(len ^ 59) & 63];

	sum = 0;
	for (i = 0; i < len; i++)
		sum += username[i];
	password[1] = codex[(sum ^ 79) & 63];

	product = 1;
	for (i = 0; i < len; i++)
		product *= username[i];
	password[2] = codex[(product ^ 85) & 63];
}

/**
 * generate_last_three - generates the last three key characters
 * @username: the username
 * @codex: the character set
 * @password: the password buffer
 */
void generate_last_three(char *username, char *codex, char *password)
{
	int i, max, sum, value;

	max = 0;
	for (i = 0; username[i] != '\0'; i++)
	{
		if (username[i] > max)
			max = username[i];
	}
	srand(max ^ 14);
	password[0] = codex[rand() & 63];

	sum = 0;
	for (i = 0; username[i] != '\0'; i++)
		sum += username[i] * username[i];
	password[1] = codex[(sum ^ 239) & 63];

	value = 0;
	for (i = 0; i < username[0]; i++)
		value = rand();
	password[2] = codex[(value ^ 229) & 63];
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

	generate_first_three(argv[1], codex, password);
	generate_last_three(argv[1], codex, password + 3);

	password[6] = '\0';
	printf("%s", password);

	return (0);
}
