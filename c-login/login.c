#include "login.h"
#include <unistd.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include "cJSON.h"

// VARIABLES

char currentAttemptUser[256];
char currentAttemptPwdPlaintext[256];
char currentAttemptPwdStr[256];

// JSON FILE AS A STRING

char *read_file(const char *filename) {
    FILE *file = fopen(filename, "rb");
    if (file == NULL) {
        perror("Failed to open file");
        return NULL;
    }

    // Find the file size
    fseek(file, 0, SEEK_END);
    long length = ftell(file);
    fseek(file, 0, SEEK_SET);

    if (length < 0) {
        fclose(file);
        return NULL;
    }

    // Allocate memory (+1 for the null terminator '\0')
    char *buffer = (char *)malloc(length + 1);
    if (buffer == NULL) {
        fclose(file);
        return NULL;
    }

    // Read the file contents into the buffer and null-terminate it
    size_t read_length = fread(buffer, 1, length, file);
    buffer[read_length] = '\0';

    fclose(file);
    return buffer;
}

// HASH

unsigned long loginh_hash_djb2(const char *str) {
    unsigned long hash = 5381;
    int c;

    while ((c = (unsigned char)*str++)) {
        hash = ((hash << 5) + hash) + c; /* hash * 33 + c */
    }

    return hash;
}

// LOGIN PROMPTER

int loginh_promptLogin(const char *file) {
    // Open the file
    printf("Please enter your username: \n");
    scanf("%255s",currentAttemptUser);
    printf("Please enter your password: \n");
    scanf("%255s",currentAttemptPwdPlaintext);
    
    // Open json file as str
    char *json_data = read_file(file);
    if (json_data == NULL) {
        printf("CODE ERROR: Couldn't find json file\n");
        return 0;
    }
    cJSON *root = cJSON_Parse(json_data);
    free(json_data);
    if (root == NULL) {
        printf("CODE ERROR: File not found, unreadable or corrupted.");
        return 0;
    }
    // Parse the string with cJSON
    unsigned long currentAttemptPwd = loginh_hash_djb2(currentAttemptPwdPlaintext);

    const cJSON *hashedPwdForUser = cJSON_GetObjectItemCaseSensitive(root, currentAttemptUser);
    if (cJSON_IsString(hashedPwdForUser) && (hashedPwdForUser->valuestring != NULL)) {
        printf("Account found!\n");
    } else {
        printf("Couldn't find Account\n");
        cJSON_Delete(root);
        return 0;
    }

    // Filtered out invalid usernames
    // Verify currentAttemptPwd == hashedPwdForUser

    // Change types for compatability
    snprintf(currentAttemptPwdStr, sizeof(currentAttemptPwdStr), "%lu", currentAttemptPwd);
    if (strcmp(currentAttemptPwdStr, hashedPwdForUser->valuestring) == 0) {
        printf("Correct password, Logging in...\n");
        cJSON_Delete(root);
        return 1;
    } else {
        printf("Incorrect Password\n");
        cJSON_Delete(root);
        return 0;
    }
}