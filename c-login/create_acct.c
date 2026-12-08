#include "login.h"
#include <unistd.h>
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include "cJSON.h"

void loginh_promptCreateAccount(const char *file) {
    char currentAttemptUser[256];
    char currentAttemptPwd[256];

    //
    printf("Enter a username:\n");
    scanf("%255s",currentAttemptUser);
    printf("Enter a password:\n");
    scanf("%255s",currentAttemptPwd);

    // Open json file as str
    char *json_data = read_file(file);
    if (json_data == NULL) {
        printf("CODE ERROR: Couldn't find json file\n");
        return;
    }
    cJSON *root = cJSON_Parse(json_data);
    free(json_data);
    if (root == NULL) {
        printf("CODE ERROR: File not found, unreadable or corrupted.");
        return;
    }

    // Check if username already exists
    if (cJSON_HasObjectItem(root, currentAttemptUser)) {
        printf("Username %s is already taken\n", currentAttemptUser);
        cJSON_Delete(root);
        return;
    }

    unsigned long password = loginh_hash_djb2(currentAttemptPwd);

    char passwordStr[32];
    snprintf(passwordStr, sizeof(passwordStr), "%lu", password);
    cJSON_AddStringToObject(root, currentAttemptUser, passwordStr);
        // 1. Serialize the updated cJSON tree into a formatted string
    char *updated_json = cJSON_Print(root);
    if (updated_json == NULL) {
        printf("CODE ERROR: Failed to serialize JSON.\n");
        cJSON_Delete(root);
        return;
    }

    FILE *fp = fopen(file, "wb");
    if (fp == NULL) {
        perror("Failed to open file for writing");
        free(updated_json);
        cJSON_Delete(root);
        return;
    }

    fputs(updated_json, fp);
    fclose(fp);

    // freeing
    free(updated_json);
    cJSON_Delete(root);

    printf("Account created successfully!\n");

}
