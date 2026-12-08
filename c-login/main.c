#include "login.h"
#include <stdio.h>

int main() {
    printf("%lu\n", loginh_hash_djb2("password"));
    if (loginh_promptLogin("examplelogin.json") == 1) {
        printf("\n\nLogged in\n\n");
    }
    return 0;
}
