/* A tape program that reads input: a name, with echo, then a greeting.
   Its exit status is the length of the name. */

#include "bvs1.h"

static char name[32];

int main(void)
{
    int len = 0;

    print("greet: your name? ");
    for (;;) {
        int c = getchar();

        if (c == '\r' || c == '\n') {
            break;
        }
        if (len < (int)sizeof name - 1) {
            name[len++] = (char)c;
            write(&name[len - 1], 1);
        }
    }

    print("\ngreet: hello, ");
    write(name, len);
    print("!\n");
    return len;
}
