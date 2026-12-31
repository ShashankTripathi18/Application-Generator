#include <stdio.h>
#include <string.h>

// function declarations
void casualApplication();
void sickApplication();
void bonafideApplication();
void apologyApplication();

// helper to clear input buffer
void clearBuffer() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

// CASUAL APPLICATION
void casualApplication() {
    char name[80], sec[20], from[15], to[15], reason[500];
    int enroll;

    clearBuffer(); // flush leftover newline

    printf("Enter Your Name:\n>>> ");
    fgets(name, sizeof(name), stdin);
    name[strcspn(name, "\n")] = 0; // remove newline

    printf("Enter Your Enrollment Number:\n>>> ");
    scanf("%d", &enroll);
    clearBuffer();

    printf("Enter Your Class:\n>>> ");
    fgets(sec, sizeof(sec), stdin);
    sec[strcspn(sec, "\n")] = 0;

    printf("Enter the Date From (DD/MM/YY):\n>>> ");
    fgets(from, sizeof(from), stdin);
    from[strcspn(from, "\n")] = 0;

    printf("Enter the Date To (DD/MM/YY):\n>>> ");
    fgets(to, sizeof(to), stdin);
    to[strcspn(to, "\n")] = 0;

    printf("Enter The Reason for Leave:\n>>> ");
    fgets(reason, sizeof(reason), stdin);
    reason[strcspn(reason, "\n")] = 0;

    FILE *fp = NULL;
    char ans[10];

    printf("\nDo you want to create a print-ready file? (yes/no)\n>>> ");
    scanf("%s", ans);

    if (strcmp(ans, "yes") == 0 || strcmp(ans, "Yes") == 0) {
        fp = fopen("LeaveApplication.txt", "w");
    }

    FILE *out = fp ? fp : stdout;

    fprintf(out, "\nTo,\nThe Counselor,\nAMTICS\n");
    fprintf(out, "Subject: Application For Casual Leave\n\n");
    fprintf(out, "Respected Sir/Madam,\n\n");
    fprintf(out, "I am %s, Enrollment Number %d, from Class %s. I would like to request leave from %s to %s for the reason: %s.\n", name, enroll, sec, from, to, reason);
    fprintf(out, "I kindly request you to grant me leave for the mentioned period. I will ensure to catch up with any missed work and assignments.\n\n");
    fprintf(out, "Thank you for considering my application.\n\n");
    fprintf(out, "Yours Truly,\n%s\n", name);

    if (fp) {
        fclose(fp);
        printf("\nDone! Created 'LeaveApplication.txt'. You can print it now.\n\n");
    } else {
        printf("\nNo file created. Displayed on screen only.\n\n");
    }
}

// SICK APPLICATION
void sickApplication() {
    char name[80], sec[20], from[15], to[15], illness[200];
    int enroll;

    clearBuffer();

    printf("Enter Your Name:\n>>> ");
    fgets(name, sizeof(name), stdin);
    name[strcspn(name, "\n")] = 0;

    printf("Enter Your Enrollment Number:\n>>> ");
    scanf("%d", &enroll);
    clearBuffer();

    printf("Enter Your Class:\n>>> ");
    fgets(sec, sizeof(sec), stdin);
    sec[strcspn(sec, "\n")] = 0;

    printf("Enter Leave From Date (DD/MM/YY):\n>>> ");
    fgets(from, sizeof(from), stdin);
    from[strcspn(from, "\n")] = 0;

    printf("Enter Leave To Date (DD/MM/YY):\n>>> ");
    fgets(to, sizeof(to), stdin);
    to[strcspn(to, "\n")] = 0;

    printf("Enter the Illness or Reason:\n>>> ");
    fgets(illness, sizeof(illness), stdin);
    illness[strcspn(illness, "\n")] = 0;

    FILE *fp = fopen("SickLeave.txt", "w");

    fprintf(fp, "To,\nThe Counselor,\nAMTICS\n");
    fprintf(fp, "Subject: Application For Sick Leave\n\n");
    fprintf(fp, "Respected Sir/Madam,\n\n");
    fprintf(fp, "I am %s, Enrollment Number %d, from Class %s. I have been suffering from %s and will not be able to attend classes from %s to %s.\n", name, enroll, sec, illness, from, to);
    fprintf(fp, "I kindly request you to grant me sick leave for the above-mentioned period.\n\n");
    fprintf(fp, "Thank you for your consideration.\n\n");
    fprintf(fp, "Yours Truly,\n%s\n", name);

    fclose(fp);
    printf("\nSickLeave.txt created successfully.\n\n");
}

// BONAFIDE CERTIFICATE APPLICATION
void bonafideApplication() {
    char name[80], sec[20], purpose[200];
    int enroll;

    clearBuffer();

    printf("Enter Your Name:\n>>> ");
    fgets(name, sizeof(name), stdin);
    name[strcspn(name, "\n")] = 0;

    printf("Enter Your Enrollment Number:\n>>> ");
    scanf("%d", &enroll);
    clearBuffer();

    printf("Enter Your Class:\n>>> ");
    fgets(sec, sizeof(sec), stdin);
    sec[strcspn(sec, "\n")] = 0;

    printf("Enter Purpose of Bonafide Certificate:\n>>> ");
    fgets(purpose, sizeof(purpose), stdin);
    purpose[strcspn(purpose, "\n")] = 0;

    FILE *fp = fopen("BonafideApplication.txt", "w");

    fprintf(fp, "To,\nThe Principal,\nAMTICS\n");
    fprintf(fp, "Subject: Request for Bonafide Certificate\n\n");
    fprintf(fp, "Respected Sir/Madam,\n\n");
    fprintf(fp, "I am %s, Enrollment Number %d, from Class %s. I kindly request you to issue a Bonafide Certificate for the purpose of %s.\n\n", name, enroll, sec, purpose);
    fprintf(fp, "I shall be grateful for your kind consideration.\n\n");
    fprintf(fp, "Yours Faithfully,\n%s\n", name);

    fclose(fp);
    printf("\nBonafideApplication.txt created successfully.\n\n");
}

// APOLOGY LETTER
void apologyApplication() {
    char name[80], sec[20], reason[300];
    int enroll;

    clearBuffer();

    printf("Enter Your Name:\n>>> ");
    fgets(name, sizeof(name), stdin);
    name[strcspn(name, "\n")] = 0;

    printf("Enter Your Enrollment Number:\n>>> ");
    scanf("%d", &enroll);
    clearBuffer();

    printf("Enter Your Class:\n>>> ");
    fgets(sec, sizeof(sec), stdin);
    sec[strcspn(sec, "\n")] = 0;

    printf("Enter Reason for Apology:\n>>> ");
    fgets(reason, sizeof(reason), stdin);
    reason[strcspn(reason, "\n")] = 0;

    FILE *fp = fopen("ApologyLetter.txt", "w");

    fprintf(fp, "To,\nThe Counselor,\nAMTICS\n");
    fprintf(fp, "Subject: Apology Letter\n\n");
    fprintf(fp, "Respected Sir/Madam,\n\n");
    fprintf(fp, "I, %s, Enrollment Number %d, from Class %s, would like to express my sincere apologies for %s.\n", name, enroll, sec, reason);
    fprintf(fp, "I assure you that such an incident will not happen again in the future.\n\n");
    fprintf(fp, "Kindly accept my apology.\n\n");
    fprintf(fp, "Yours Faithfully,\n%s\n", name);

    fclose(fp);
    printf("\nApologyLetter.txt created successfully.\n\n");
}

// MAIN FUNCTION
int main() {
    int choice;

    printf("Welcome to The College Application Generator\n\n");

    while (1) {
        printf("You can generate the following applications:\n");
        printf("1. Casual Leave Application\n");
        printf("2. Sick Leave Application\n");
        printf("3. Bonafide Certificate Application\n");
        printf("4. Apology Letter\n");
        printf("5. Exit\n");
        printf("Enter Your Choice:\n>>> ");
        scanf("%d", &choice);

        switch (choice) {
            case 1: casualApplication(); break;
            case 2: sickApplication(); break;
            case 3: bonafideApplication(); break;
            case 4: apologyApplication(); break;
            case 5: printf("\nThank you for using College Application Generator. Goodbye!\n"); return 0;
            default: printf("\nInvalid Choice. Try again.\n\n");
        }
    }
}