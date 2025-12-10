#ifndef ACCESS_H
#define ACCESS_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_USERS 3
#define USERNAME_LEN 10
#define PIN_LEN 7
#define MAX_FAILED 3


typedef struct{
    char username[USERNAME_LEN];
    char pin[PIN_LEN];
    int failed;
    int locked;
} User;


extern User users[MAX_USERS];
extern int user_count;
extern int logged_in_index;

int read_line(char *buf, int size);
int read_int(const char *prompt);



int find_user_index(const char *username);
void register_user(void);
void user_login(void);


double *read_dataset(const char *filename, int *n);
double mean(const double *a, int n);
double median(const double *a, int n);
void analyse_dataset(void);

/*the menu*/

void print_menu(void);

#endif 