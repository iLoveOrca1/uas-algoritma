#include <stdio.h>
#include <string.h>

int load_akun(char *username, char *password) 
{
        FILE *fFile_Handler = fopen("akun.txt", "r");

        if (fFile_Handler == NULL) {
                printf("Error:  Akun belum ada!.\n");
                return 1;
        }

        fscanf(fFile_Handler, "%39[^;];%39[^;]\n", username, password);

        fclose(fFile_Handler);
        return 0;
};

int menu_login(char *username, char *password) 
{
        char username_input[40];
        char password_input[40];

        printf("==== Login ====\n");

        printf("Masukkan username: ");
        if (fgets(username_input, sizeof(username_input), stdin) == NULL) {
                return 1;
        }
        username_input[strcspn(username_input, "\r\n")] = '\0';

        printf("Masukkan password: ");
        if (fgets(password_input, sizeof(password_input), stdin) == NULL) {
                return 1;
        }
        password_input[strcspn(password_input, "\r\n")] = '\0';

        if (strcmp(username, username_input) != 0 || strcmp(password, password_input) != 0) {
                printf("Username atau password salah!\n");
                return 1;
        }

        printf("\nLogin berhasil!\n");
        return 0;
}
