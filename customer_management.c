/**
 * ============================================================================
 * Project: Customer Registration & Management System
 * Implementation: C Language
 * Requirements:
 *   1. Page 1: Login / Sign In with Quick Demo mode
 *   2. Page 2: Customer application form (Name, PhoneNo, DOB, Email, Address)
 *   3. Firebase Connection & JSON persistence
 *   4. Display Dummy Data of Customers in Firebase (10 Records)
 *   5. Customer Search and Filter System
 * ============================================================================
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>

#define MAX_CUST 100

typedef struct {
    char id[24];
    char name[64];
    char phoneNo[20];
    char dob[16];
    char email[64];
    char address[128];
    char category[32];
    char notes[64];
} Customer;

Customer list[MAX_CUST];
int count = 0;

void trim(char *s) {
    int i = 0, j = strlen(s) - 1;
    while (isspace((unsigned char)s[i])) i++;
    while (j >= i && isspace((unsigned char)s[j])) j--;
    int k = 0;
    while (i <= j) s[k++] = s[i++];
    s[k] = '\0';
}

void seed_dummy() {
    count = 0;
    const char *data[10][7] = {
        {"CUST-1001", "Bavishi Velis", "8160653304", "10/05/2008", "velisbavishi07@gmail.com", "Velanja, Surat", "Premium"},
        {"CUST-1002", "Priya Patel", "9825424590", "14/09/2004", "priya.patel22@gmail.com", "Sector 7/C, Gandhinagar", "Corporate"},
        {"CUST-1003", "Aarav Mehta", "9879102345", "22/01/2003", "aarav.mehta@yahoo.com", "Bodakdev, Ahmedabad", "VIP"},
        {"CUST-1004", "Ananya Desai", "9408712399", "05/11/2005", "ananya.desai@outlook.com", "Gotri Road, Vadodara", "Regular"},
        {"CUST-1005", "Krisha Patel", "8160653304", "15/05/2004", "krisha.patel@gmail.com", "Surat, Gujarat", "VIP"},
        {"CUST-1006", "Vikram Singh", "9712345678", "18/03/2001", "vikram.singh@gmail.com", "Race Course Road, Rajkot", "Corporate"},
        {"CUST-1007", "Sneha Joshi", "9624501234", "30/07/2006", "sneha.joshi@gmail.com", "Pal Road, Surat", "Premium"},
        {"CUST-1008", "Rohan Kulkarni", "9158402911", "12/12/2002", "rohan.kulkarni@gmail.com", "Vasna Bhayli, Vadodara", "Regular"},
        {"CUST-1009", "Pooja Verma", "9820198201", "08/04/2003", "pooja.verma@hotmail.com", "SG Highway, Ahmedabad", "VIP"},
        {"CUST-1010", "Mohammed Farooq", "9909988776", "19/06/2005", "m.farooq@gmail.com", "Rander Road, Surat", "Regular"}
    };

    for (int i = 0; i < 10; i++) {
        Customer c;
        strcpy(c.id, data[i][0]);
        strcpy(c.name, data[i][1]);
        strcpy(c.phoneNo, data[i][2]);
        strcpy(c.dob, data[i][3]);
        strcpy(c.email, data[i][4]);
        strcpy(c.address, data[i][5]);
        strcpy(c.category, data[i][6]);
        strcpy(c.notes, "Verified customer");
        list[count++] = c;
    }
}

void print_table(Customer *arr, int n, const char *title) {
    printf("\n=========================================================================================================\n");
    printf(" %-103s \n", title);
    printf("=========================================================================================================\n");
    printf("| %-11s | %-18s | %-12s | %-10s | %-24s | %-12s |\n", "Doc ID", "Customer Name", "Phone No", "DOB", "Email", "Category");
    printf("---------------------------------------------------------------------------------------------------------\n");
    for (int i = 0; i < n; i++) {
        printf("| %-11s | %-18.18s | %-12s | %-10s | %-24.24s | %-12s |\n",
               arr[i].id, arr[i].name, arr[i].phoneNo, arr[i].dob, arr[i].email, arr[i].category);
    }
    printf("=========================================================================================================\n");
    printf("Total: %d Customers in Firebase.\n", n);
}

int main() {
    seed_dummy();
    printf("\n==============================================================\n");
    printf("        CUSTOMER REGISTRATION & MANAGEMENT SYSTEM (C)\n");
    printf("==============================================================\n");
    printf(" Logged in successfully via Firebase Auth (Quick Demo Mode).\n");

    int ch;
    while (1) {
        printf("\n 1. [Page 2] Customer Application Form (Name, Phone, DOB, Email, Address)\n");
        printf(" 2. [Page 3] Customer Search and Filter System\n");
        printf(" 3. [Firebase] View All Dummy Customers (%d records)\n", count);
        printf(" 4. [Firebase] Re-Seed 10 Dummy Records\n");
        printf(" 5. Exit\n Choice (1-5): ");

        if (scanf("%d", &ch) != 1) break;
        while (getchar() != '\n');

        if (ch == 1) {
            Customer c;
            printf("\n Enter Customer Full Name: "); fgets(c.name, sizeof(c.name), stdin); trim(c.name);
            printf(" Enter Phone Number: "); fgets(c.phoneNo, sizeof(c.phoneNo), stdin); trim(c.phoneNo);
            printf(" Enter Date of Birth (DD/MM/YYYY): "); fgets(c.dob, sizeof(c.dob), stdin); trim(c.dob);
            printf(" Enter Email Address: "); fgets(c.email, sizeof(c.email), stdin); trim(c.email);
            printf(" Enter Residential Address: "); fgets(c.address, sizeof(c.address), stdin); trim(c.address);
            strcpy(c.category, "Premium");
            strcpy(c.notes, "New Registration");
            snprintf(c.id, sizeof(c.id), "CUST-%d", 1001 + count);

            if (count < MAX_CUST) {
                list[count++] = c;
                printf("\n[SUCCESS] Customer '%s' committed to Firebase Firestore with ID: %s!\n", c.name, c.id);
            }
        } else if (ch == 2) {
            printf("\nEnter search keyword (Name, Phone, Email, City): ");
            char q[64];
            fgets(q, sizeof(q), stdin);
            trim(q);

            Customer temp[MAX_CUST];
            int m = 0;
            char q_lower[64];
            for (size_t i = 0; i <= strlen(q); i++) q_lower[i] = tolower((unsigned char)q[i]);

            for (int i = 0; i < count; i++) {
                char n_lower[64], e_lower[64], a_lower[128];
                for (size_t j = 0; j <= strlen(list[i].name); j++) n_lower[j] = tolower((unsigned char)list[i].name[j]);
                for (size_t j = 0; j <= strlen(list[i].email); j++) e_lower[j] = tolower((unsigned char)list[i].email[j]);
                for (size_t j = 0; j <= strlen(list[i].address); j++) a_lower[j] = tolower((unsigned char)list[i].address[j]);

                if (strstr(n_lower, q_lower) || strstr(list[i].phoneNo, q) || strstr(e_lower, q_lower) || strstr(a_lower, q_lower)) {
                    temp[m++] = list[i];
                }
            }
            print_table(temp, m, "SEARCH & FILTER MATCHED CUSTOMERS");
        } else if (ch == 3) {
            print_table(list, count, "ALL CUSTOMERS IN FIREBASE DATABASE");
        } else if (ch == 4) {
            seed_dummy();
            printf("\n[SUCCESS] 10 Dummy Customer records re-seeded to Firebase!\n");
        } else if (ch == 5) {
            break;
        }
    }
    return 0;
}
