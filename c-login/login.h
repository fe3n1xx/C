#ifndef LOGIN_H
#define LOGIN_H

unsigned long loginh_hash_djb2(const char *str);
int loginh_promptLogin(const char *file);
void loginh_promptCreateAccount(const char *file);
char *read_file(const char *filename);

#endif