
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "store.h"

/*
 * Commands:
 * ADD <id> <uid> <data>
 * GET <id>
 * SET <id> <data>
 * DEL <id>
 * CLEAR
 * EXIT
 */

/* Remove newline characters from the end of a line. */
static void trim_newline(char *s)
{
        size_t n;

        if (!s)
                return;

        n = strlen(s);

        while (n > 0 && (s[n - 1] == '\n' || s[n - 1] == '\r')) {
                s[n - 1] = '\0';
                n--;
        }
}

/* Skip spaces and extract one word. */
static char *next_word(char **cursor)
{
        char *word;

        if (!cursor || !*cursor)
                return NULL;

        while (**cursor == ' ')
                (*cursor)++;

        if (**cursor == '\0')
                return NULL;

        word = *cursor;

        while (**cursor && **cursor != ' ')
                (*cursor)++;

        if (**cursor) {
                **cursor = '\0';
                (*cursor)++;
        }

        return word;
}

/* Return the remaining text after skipping leading spaces. */
static char *get_rest(char **cursor)
{
        if (!cursor || !*cursor)
                return NULL;

        while (**cursor == ' ')
                (*cursor)++;

        if (**cursor == '\0')
                return NULL;

        return *cursor;
}

/* Add a new session. */
static void cmd_add(store_t *st, char *id, char *uid_s, char *data_s)
{
        unsigned int uid;
        session_t *s;

        if (!id || !uid_s || !data_s) {
                puts("NO");
                return;
        }

        uid = (unsigned int)strtoul(uid_s, NULL, 10);

        s = session_create(id, uid,
                           (const unsigned char *)data_s,
                           strlen(data_s));

        if (!s) {
                puts("NO");
                return;
        }

        if (!store_add(st, s)) {
                session_destroy(s);
                puts("NO");
                return;
        }

        puts("OK");
}

/* Find and display a session. */
static void cmd_get(store_t *st, char *id)
{
        session_t *s;

        if (!id) {
                puts("NOTFOUND");
                return;
        }

        s = store_get(st, id);

        if (!s) {
                puts("NOTFOUND");
                return;
        }

        printf("FOUND %s %u %lu\n",
               s->id ? s->id : "(null)",
               s->uid,
               (unsigned long)s->data_len);
}

/* Update the data of an existing session. */
static void cmd_set(store_t *st, char *id, char *data_s)
{
        session_t *s;

        if (!id || !data_s) {
                puts("NO");
                return;
        }

        s = store_get(st, id);

        if (!s) {
                puts("NO");
                return;
        }

        if (!session_set_data(s,
                              (const unsigned char *)data_s,
                              strlen(data_s))) {
                puts("NO");
                return;
        }

        puts("OK");
}

/* Delete a session. */
static void cmd_del(store_t *st, char *id)
{
        if (!id) {
                puts("NO");
                return;
        }

        if (!store_delete(st, id, NULL)) {
                puts("NO");
                return;
        }

        puts("OK");
}

int main(void)
{
        store_t st;
        char line[512];
        char *cursor;
        char *cmd;
        char *a;
        char *b;
        char *c;

        store_init(&st);

        while (fgets(line, sizeof(line), stdin)) {
                trim_newline(line);

                cursor = line;
                cmd = next_word(&cursor);

                if (!cmd)
                        continue;

                if (strcmp(cmd, "ADD") == 0) {
                        a = next_word(&cursor);
                        b = next_word(&cursor);
                        c = get_rest(&cursor);

                        cmd_add(&st, a, b, c);

                } else if (strcmp(cmd, "GET") == 0) {
                        a = next_word(&cursor);
                        cmd_get(&st, a);

                } else if (strcmp(cmd, "SET") == 0) {
                        a = next_word(&cursor);
                        b = get_rest(&cursor);

                        cmd_set(&st, a, b);

                } else if (strcmp(cmd, "DEL") == 0) {
                        a = next_word(&cursor);
                        cmd_del(&st, a);

                } else if (strcmp(cmd, "CLEAR") == 0) {
                        store_destroy(&st);
                        store_init(&st);
                        puts("OK");

                } else if (strcmp(cmd, "EXIT") == 0) {
                        break;

                } else {
                        puts("NO");
                }
        }

        store_destroy(&st);

        return 0;
}
