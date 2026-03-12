/*
 * ============================================================
 *  CONTACTS SYSTEM  —  Assignment 1 (L2)
 *  Structure follows the InteractiveMenu.c example
 * ============================================================
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* ── Constants ─────────────────────────────────────────────
 * #define replaces the name with the value before compiling.
 * No memory used — it's just a text substitution.
 */
#define MAX_CONTACTS 100   /* maximum number of contacts we can store */
#define MAX_LEN      100   /* maximum length of any single text field  */

/* ── Structure ─────────────────────────────────────────────
 * A struct groups related variables under one name.
 * This describes ONE contact (like one row in a table).
 */
struct Contact {
    char phone[MAX_LEN];    /* phone number  — MANDATORY */
    char label[MAX_LEN];    /* name/label    — MANDATORY */
    char company[MAX_LEN];  /* company       — optional  */
    char email[MAX_LEN];    /* e-mail        — optional  */
    int  blocked;           /* 0 = normal, 1 = blocked   */
};

/* ── Global data ───────────────────────────────────────────
 * contacts[]    → array of 100 Contact structs (pre-allocated slots)
 * contactCount  → how many slots are actually filled (starts at 0)
 *
 * Global variables exist for the whole life of the program.
 */
struct Contact contacts[MAX_CONTACTS];
int contactCount = 0;

/* ── Function prototypes ───────────────────────────────────
 * Tells the compiler these functions exist so we can call them
 * from main() even though their bodies are written further down.
 */void clear_screen();void header();
void add();
void display();
void delete();
void block();
void search();
void menu(int op);

/* ===========================================================
 *  clear_screen — clears the terminal (Windows and Linux/WSL)
 * ===========================================================*/
void clear_screen()
{
#ifdef _WIN32
    system("cls");
#else
    system("clear");
#endif
}

/* ===========================================================
 *  press_enter_to_continue — waits for the user to press Enter
 * ===========================================================*/
void press_enter_to_continue()
{
    printf("\nPress Enter to go back...");
    getchar();
}

/* ===========================================================
 *  header — prints the menu options on screen
 * ===========================================================*/
void header()
{
    printf("--------------------------\n");
    printf("1 - Add contact\n");
    printf("2 - Display all contacts\n");
    printf("3 - Delete contact\n");
    printf("4 - Block / Unblock\n");
    printf("5 - Search contacts\n");
    printf("0 - Exit\n");
    printf("--------------------------\n");
}

/* ===========================================================
 *  add — reads input from the user and saves a new contact
 * ===========================================================*/
void add()
{
    /* Check if there is still room in the array */
    if (contactCount >= MAX_CONTACTS) {
        printf("Contact list is full!\n");
        return;   /* exit the function early */
    }

    /* Pointer to the next free slot in the array.
     * contacts[contactCount] is the next empty slot.
     * & gives us its ADDRESS, which we store in the pointer c.
     * This way we write c->field instead of contacts[contactCount].field */
    struct Contact *c = &contacts[contactCount];

    /* --- Phone number (mandatory) --- */
    printf("Phone number (mandatory): ");
    /* fgets reads a whole line safely into the buffer.
     * stdin means "read from the keyboard". */
    fgets(c->phone, MAX_LEN, stdin);
    /* fgets keeps the '\n' (Enter key) at the end of the string.
     * strcspn finds its position; we replace it with '\0' to cut it off. */
    c->phone[strcspn(c->phone, "\n")] = '\0';

    /* strlen counts the characters; 0 means the user pressed Enter only */
    if (strlen(c->phone) == 0) {
        printf("Phone is mandatory. Contact not saved.\n");
        return;
    }

    /* --- Label / Name (mandatory) --- */
    printf("Name / Label (mandatory): ");
    fgets(c->label, MAX_LEN, stdin);
    c->label[strcspn(c->label, "\n")] = '\0';

    if (strlen(c->label) == 0) {
        printf("Name is mandatory. Contact not saved.\n");
        return;
    }

    /* --- Company (optional) --- */
    printf("Company      (Enter to skip): ");
    fgets(c->company, MAX_LEN, stdin);
    c->company[strcspn(c->company, "\n")] = '\0';

    /* --- Email (optional) --- */
    printf("Email        (Enter to skip): ");
    fgets(c->email, MAX_LEN, stdin);
    c->email[strcspn(c->email, "\n")] = '\0';

    c->blocked = 0;   /* new contacts start as not blocked */

    contactCount++;   /* mark this slot as used */

    printf("Contact saved! (%d/%d)\n", contactCount, MAX_CONTACTS);
}

/* ===========================================================
 *  display — prints every contact stored in the array
 * ===========================================================*/
void display()
{
    if (contactCount == 0) {
        printf("No contacts saved yet.\n");
        press_enter_to_continue();
        return;
    }

    printf("\n===== CONTACTS (%d) =====\n", contactCount);

    /* Loop from index 0 to contactCount-1.
     * Arrays in C are 0-based, so the first element is contacts[0]. */
    for (int i = 0; i < contactCount; i++) {
        /* i+1 so the display starts from 1 (more natural for users) */
        printf("\n[%d] %s  |  %s", i + 1, contacts[i].label, contacts[i].phone);

        /* contacts[i].company[0] checks if the first character is not '\0'
         * (i.e. the field is not empty) */
        if (contacts[i].company[0])
            printf("\n     Company : %s", contacts[i].company);
        if (contacts[i].email[0])
            printf("\n     Email   : %s", contacts[i].email);
        if (contacts[i].blocked)
            printf("\n     *** BLOCKED ***");

        printf("\n");
    }

    press_enter_to_continue();
}

/* ===========================================================
 *  delete — removes a contact by phone number
 * ===========================================================*/
void delete()
{
    if (contactCount == 0) {
        printf("No contacts to delete.\n");
        return;
    }

    char phone[MAX_LEN];
    printf("Enter phone number to delete: ");
    fgets(phone, MAX_LEN, stdin);
    phone[strcspn(phone, "\n")] = '\0';

    /* Linear search: go through every contact one by one */
    for (int i = 0; i < contactCount; i++) {
        /* strcmp compares two strings.
         * Returns 0 when they are EQUAL. */
        if (strcmp(contacts[i].phone, phone) == 0) {

            /* Shift every contact after index i one place to the left.
             * This overwrites the deleted slot with the next contact,
             * and so on, closing the gap. */
            for (int j = i; j < contactCount - 1; j++) {
                contacts[j] = contacts[j + 1];  /* copy entire struct */
            }

            contactCount--;   /* one fewer contact */
            printf("Contact deleted.\n");
            return;
        }
    }

    printf("No contact found with phone: %s\n", phone);
}

/* ===========================================================
 *  block — toggles the blocked flag on a contact
 * ===========================================================*/
void block()
{
    char phone[MAX_LEN];
    printf("Enter phone number to block/unblock: ");
    fgets(phone, MAX_LEN, stdin);
    phone[strcspn(phone, "\n")] = '\0';

    for (int i = 0; i < contactCount; i++) {
        if (strcmp(contacts[i].phone, phone) == 0) {
            /* The ! operator flips 0 to 1 and 1 to 0 */
            contacts[i].blocked = !contacts[i].blocked;

            /* Ternary: condition ? value_if_true : value_if_false */
            printf("Contact is now %s.\n",
                   contacts[i].blocked ? "BLOCKED" : "UNBLOCKED");
            press_enter_to_continue();
            return;
        }
    }

    printf("No contact found with phone: %s\n", phone);
    press_enter_to_continue();
}

/* ===========================================================
 *  search — finds contacts by a chosen field (substring match)
 * ===========================================================*/
void search()
{
    printf("Search by:\n");
    printf("  1 - Phone\n");
    printf("  2 - Name\n");
    printf("  3 - Company\n");
    printf("  4 - Email\n");
    printf("Field: ");

    int field;
    scanf("%d", &field);
    /* scanf leaves '\n' in the buffer; consume it before fgets */
    while (getchar() != '\n');

    if (field < 1 || field > 4) {
        printf("Invalid field.\n");
        return;
    }

    char query[MAX_LEN];
    printf("Search term: ");
    fgets(query, MAX_LEN, stdin);
    query[strcspn(query, "\n")] = '\0';

    int found = 0;

    for (int i = 0; i < contactCount; i++) {
        /* Pick which field to search based on the user's choice.
         * value is a pointer (char *) that points to the right field. */
        char *value = NULL;
        switch (field) {
            case 1: value = contacts[i].phone;   break;
            case 2: value = contacts[i].label;   break;
            case 3: value = contacts[i].company; break;
            case 4: value = contacts[i].email;   break;
        }

        /* strstr checks if query appears anywhere inside value.
         * Returns NULL if not found. */
        if (strstr(value, query) != NULL) {
            found++;
            printf("[%d] %s | %s\n", found, contacts[i].label, contacts[i].phone);
        }
    }

    if (found == 0)
        printf("No results for \"%s\".\n", query);
    else
        printf("%d result(s) found.\n", found);

    press_enter_to_continue();
}

/* ===========================================================
 *  menu — dispatches to the right function based on option
 * ===========================================================*/
void menu(int op)
{
    clear_screen();
    switch (op) {
        case 1:
            add();
            break;
        case 2:
            display();
            break;
        case 3:
            delete();
            break;
        case 4:
            block();
            break;
        case 5:
            search();
            break;
        default:
            /* This is reached when op == 0 (Exit) */
            printf("EXIT!\n");
    }
}

/* ===========================================================
 *  main — entry point; runs the menu loop
 *
 *  argc -> number of command-line arguments (program name = 1)
 *  argv -> array of argument strings
 * ===========================================================*/
int main(int argc, char *argv[])
{
    /* If the user launched the program with an extra argument,
     * print it. Example:  ./contacts debug  -> argv[1] = "debug" */
    if (argc > 1) {
        printf("Launched with argument: %s\n", argv[1]);
    }

    int option;

    /* do-while: the body runs at least once.
     * The loop continues while option is between 1 and 5 (valid menu items).
     * When option == 0, the condition is false -> loop ends. */
    do {
        clear_screen();
        header();
        printf("Enter option: ");
        scanf("%d", &option);
        /* Consume the leftover '\n' so the next fgets works correctly */
        while (getchar() != '\n');
        menu(option);
    } while (option > 0 && option <= 5);

    return 0;
}
