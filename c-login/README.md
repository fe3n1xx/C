# c-login
completely obsolete djb2 c login header <br>
4 main functions: <br>
```
loginh_hash_djb2(const char *str); - returns unsigned long 
loginh_promptLogin(const char *file); - returns int 
loginh_promptCreateAccount(const char *file); - returns void
```
for file thats the json file where your username and passwords are stored <br>
djb2 is completely obselete and unsecure but its cool so worth a try