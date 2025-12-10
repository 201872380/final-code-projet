#include "access.h"

User users[MAX_USERS];
int user_count=0;


int logged_in_index=-1;


int read_line(char *buf, int size){
    fgets(buf, size, stdin);
    int len= strlen(buf);
    
    if (len>0 && buf[len-1]== '\n') {
        buf[len-1]='\0';
        len--;
    }
    if(len==0) return 0;
    return 1;
}

int read_int(const char *prompt){
    char buffer [32];
    printf("%s", prompt);
    fgets(buffer, sizeof(buffer), stdin);
    return atoi(buffer);
}

int find_user_index(const char *username){
    for (int i=0; i<user_count; i++){
        if(strcmp(users[i].username, username)==0){return i;
        }
    }
    return -1;
}

void register_user(void){
    char username[USERNAME_LEN];
    char pin[PIN_LEN];
    printf("\n=== Register user ===\n");
    if (user_count>=MAX_USERS){
        printf("User limit reached (%d users max).\n", MAX_USERS);
        return;
    }
    printf("Choose username (no spaces):");
    if(!read_line(username, sizeof(username))){
        printf("Error reading username. \n");
        return;
    }
    printf("Choose PIN (digits only please.)\n");
    if(!read_line(pin, sizeof(pin))){
        printf("Error reading PIN.\n");
        return;
    }

    User *u=&users[user_count];
    strncpy(u->username, username, USERNAME_LEN-1);
    u->username[USERNAME_LEN-1]= '\0';

    strncpy(u->pin, pin, PIN_LEN-1);
    u->pin[PIN_LEN-1]='\0';

    u->failed=0;
    u->locked=0;

    user_count++;
    printf("User '%s' registered.\n", u->username);
}

void user_login(void){
    char username[USERNAME_LEN];
    char pin[PIN_LEN];
    printf("\n=== User login ===\n");
    printf("Username: ");
   if (!read_line(username, sizeof(username))) {
        printf("Error reading username.\n");
        return;
    }
    printf("PIN: ");

     if (!read_line(pin, sizeof(pin))) {
        printf("Error reading pin.\n");
        return;
    }
    int idx=find_user_index(username);
    if(idx==-1){
        printf("Unknown user.\n");
        return;
    }

    User *u=&users[idx];

    if(u->locked){
        printf("Account is locked.\n");
        return;
    }
    if(strcmp(u->pin, pin)==0){
        printf("Access granted. Welcome.\n");
        u->failed=0;
        logged_in_index=idx;
    } else{
        printf("incorrect pin.\n");
        u->failed++;
    
    if(u->failed >= MAX_FAILED){
        u->locked=1;
        printf("Too many failed attempts, Account locked.\n");
    } else{
        printf("Failed attempts: %d\n", u->failed);
    }
}
}

void bubble_sort(double *a, int n) {
    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - i - 1; j++) {
            if (a[j] > a[j + 1]) {
                double temp = a[j];
                a[j] = a[j + 1];
                a[j + 1] = temp;
            }
        }
    }
}

double *read_dataset(const char *filename, int *n){
    FILE *fp=fopen(filename, "r");
    if(!fp){
        printf("COuld nont open file.\n");
        *n=0;
        return NULL;
    }
    int cap=10;
    int count=0;
    double *a=malloc(cap *sizeof(double));
        if (!a) {
        printf(" malloc failed.\n");
        fclose(fp);
        *n = 0;
        return NULL;
    }
    double x;
    while (fscanf(fp, "%lf", &x)==1){
        if(count==cap){
            cap*=2;
            double *temp=realloc(a, cap *sizeof(double));
                        if (!temp) {
                printf("realoc failed.\n");
                free(a);      
                fclose(fp);
                *n = 0;
                return NULL;
            }
            a=temp;
        }
        a[count++]=x;
        
    }
    fclose(fp);
    *n=count;
    return a;
}

double mean(const double *a, int n){
    double sum=0;
    for(int i=0; i<n; i++){
        sum+=a[i];
    }
    return sum/n;
}

double median(const double *a, int n){


    double *copy=malloc(n *sizeof(double));
    memcpy(copy, a, n*sizeof(double));

    bubble_sort(copy, n);

    double med;
    if(n%2==1){
        med= copy[n/2];
    } else{
        med=(copy[n/2-1]+copy[n/2])/2.0;
    }
    free(copy);
    return med;
}

void analyse_dataset(void){

    if(logged_in_index==-1){
        printf("You must be logged in to use this feature.\n");
        return;
    }
    char filename[100];
    printf("Enter file name.\n");

    read_line(filename, sizeof(filename));

    int n;
    double *data=read_dataset(filename,&n);

    if(!data || n==0){
        printf("No data was found.\n");
        free(data);
        return;
    }
    printf("Mean = %.4f\n", mean(data,n));
    printf("Median = %.4f\n", median(data,n));
    
    free(data);
}



void print_menu(void){
    printf("\n=============================\n");
    printf("  User authentication and data analysis system\n");
    printf("=============================\n");
    printf("1) Register new user\n");
    printf("2) User login\n");
    printf("3) analyse dataset (requires login)\n");
    printf("0) Exit\n");
    if(logged_in_index!=-1){
        printf("Currently logged in as: %s.\n", users[logged_in_index].username);
    } else{
        printf("Not logged in yet.\n");
    }
}
 
