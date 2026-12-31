#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define RESET  "\033[0m"
#define BOLD   "\033[1m"
#define CYAN   "\033[36m"
#define GREEN  "\033[32m"
#define YELLOW "\033[33m"
#define RED    "\033[31m"
#define LINE   "+----------------------------------------------------------+"

void clearScreen() {
    printf("\033[2J\033[H");
}

void header(const char *title) {
    clearScreen();
    printf(CYAN BOLD "%s\n|  %-56s|\n%s\n\n" RESET, LINE, title, LINE);
}

/* Reads one line. Extra characters are thrown away. */
void readLine(char *buf, int size) {
    if (!fgets(buf, size, stdin)) exit(0);
    if (!strchr(buf, '\n')) {
        int c;
        while ((c = getchar()) != '\n' && c != EOF);
    }
    buf[strcspn(buf, "\r\n")] = 0;
}

/* Asks until the field is not empty */
void ask(const char *label, char *buf, int size) {
    while (1) {
        printf(YELLOW "  %s\n" RESET "  >> ", label);
        readLine(buf, size);
        if (buf[0]) return;
        printf(RED "  This field cannot be empty.\n" RESET);
    }
}

/* Shows the letter on screen and saves it if the user wants */
void finish(const char *file, const char *to, const char *subject,
            const char *body, const char *closing, const char *name) {
    char letter[2000], ans[10];

    snprintf(letter, sizeof(letter),
             "To,\nThe %s,\nAMTICS\nSubject: %s\n\nRespected Sir/Madam,\n\n"
             "%s\n\nYours %s,\n%s\n",
             to, subject, body, closing, name);

    header("PREVIEW");
    printf("%s\n%s\n%s\n\n", LINE, letter, LINE);

    printf(YELLOW "  Save as %s? (y/n)\n" RESET "  >> ", file);
    readLine(ans, sizeof(ans));

    if (ans[0] == 'y' || ans[0] == 'Y') {
        FILE *fp = fopen(file, "w");
        if (fp) {
            fputs(letter, fp);
            fclose(fp);
            printf(GREEN "\n  Saved %s\n" RESET, file);
        } else {
            printf(RED "\n  Could not create the file.\n" RESET);
        }
    } else {
        printf("\n  File not saved.\n");
    }
    printf("\n  Press Enter to go back to the menu...");
    readLine(ans, sizeof(ans));
}

void application(int type) {
    const char *titles[] = {"CASUAL LEAVE APPLICATION", "SICK LEAVE APPLICATION",
                            "BONAFIDE CERTIFICATE APPLICATION", "APOLOGY LETTER"};
    char name[80], enroll[20], sec[20], from[15], to[15], reason[500];
    char who[200], body[1200];

    header(titles[type - 1]);
    ask("Your Name", name, sizeof(name));
    ask("Enrollment Number", enroll, sizeof(enroll));
    ask("Class", sec, sizeof(sec));
    if (type <= 2) {
        ask("Leave From (DD/MM/YY)", from, sizeof(from));
        ask("Leave To (DD/MM/YY)", to, sizeof(to));
    }
    ask(type == 2 ? "Illness or Reason" :
        type == 3 ? "Purpose of Certificate" : "Reason", reason, sizeof(reason));

    snprintf(who, sizeof(who), "%s, Enrollment Number %s, from Class %s",
             name, enroll, sec);

    if (type == 1) {
        snprintf(body, sizeof(body),
            "I am %s. I would like to request leave from %s to %s for the reason: %s.\n"
            "I kindly request you to grant me leave for the mentioned period. "
            "I will ensure to catch up with any missed work and assignments.\n\n"
            "Thank you for considering my application.", who, from, to, reason);
        finish("LeaveApplication.txt", "Counselor", "Application For Casual Leave",
               body, "Truly", name);
    } else if (type == 2) {
        snprintf(body, sizeof(body),
            "I am %s. I have been suffering from %s and will not be able to attend "
            "classes from %s to %s.\nI kindly request you to grant me sick leave "
            "for the above-mentioned period.\n\nThank you for your consideration.",
            who, reason, from, to);
        finish("SickLeave.txt", "Counselor", "Application For Sick Leave",
               body, "Truly", name);
    } else if (type == 3) {
        snprintf(body, sizeof(body),
            "I am %s. I kindly request you to issue a Bonafide Certificate for the "
            "purpose of %s.\n\nI shall be grateful for your kind consideration.",
            who, reason);
        finish("BonafideApplication.txt", "Principal", "Request for Bonafide Certificate",
               body, "Faithfully", name);
    } else {
        snprintf(body, sizeof(body),
            "I, %s, would like to express my sincere apologies for %s.\n"
            "I assure you that such an incident will not happen again in the future.\n\n"
            "Kindly accept my apology.", who, reason);
        finish("ApologyLetter.txt", "Counselor", "Apology Letter",
               body, "Faithfully", name);
    }
}

int main() {
    char choice[10];
    const char *error = "";

    system(""); /* turns on colors in the Windows console */

    while (1) {
        header("COLLEGE APPLICATION GENERATOR");
        printf("   [1]  Casual Leave Application\n");
        printf("   [2]  Sick Leave Application\n");
        printf("   [3]  Bonafide Certificate Application\n");
        printf("   [4]  Apology Letter\n");
        printf("   [5]  Exit\n\n");
        printf(RED "%s" RESET, error);
        printf(YELLOW "  Enter Your Choice\n" RESET "  >> ");
        readLine(choice, sizeof(choice));
        error = "";

        if (strlen(choice) == 1 && choice[0] >= '1' && choice[0] <= '4')
            application(choice[0] - '0');
        else if (strcmp(choice, "5") == 0)
            break;
        else
            error = "  Invalid choice. Try again.\n";
    }
    printf(GREEN "\n  Thank you for using College Application Generator. Goodbye!\n" RESET);
    return 0;
}
