#include "login.h"
#include <stdio.h>
#include <string.h>

char input[256];

int main() {
    printf("%lu\n", loginh_hash_djb2("password"));

    printf("login (l) or create account (c)\n");

    scanf("%s",&input);

    if (strcmp(input, "l") == 0) {
        if (loginh_promptLogin("examplelogin.json") == 1) {
            printf("\n\nLogged in\n\n");
        }
    }
    if (strcmp(input, "c") == 0) {
        loginh_promptCreateAccount("examplelogin.json");
    }
    return 0;
}
