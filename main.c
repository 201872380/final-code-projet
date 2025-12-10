#include "access.h"

int main(void) {

    while (1) {
        print_menu();
        int choice = read_int("Choose an option: ");

        switch (choice) {
            case 1: register_user();     break;
            case 2: user_login();        break;
            case 3: analyse_dataset();   break;
            case 0:
                return 0;   

            default:
                printf("Invalid option.\n");
        }   
    }       

    return 0;
}   



