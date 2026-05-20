#include <stdio.h>
#include <string.h>
#include <stdlib.h>

typedef struct { int id; char name[50]; float m, a; } Student;
Student db[100];
int n = 0;

void rw(int s) {
    FILE *f = fopen("s.dat", s ? "wb" : "rb");
    if (f) { s ? fwrite(db, sizeof(Student), n, f) : (n = fread(db, sizeof(Student), 100, f)); fclose(f); }
}

void add() {
    int id, i, j = -1;
    printf("ID: "); scanf("%d", &id);
    for (i = 0; i < n; i++) if (db[i].id == id) j = i;
    int idx = (j != -1) ? j : n++;
    db[idx].id = id;
    printf("Name, Marks, Attnd: "); scanf(" %[^\n] %f %f", db[idx].name, &db[idx].m, &db[idx].a);
}

void find(int all) {
    char t[50];
    if (!all) { printf("Search: "); scanf(" %[^\n]", t); }

    printf("\nID\tNAME\t\t\t\tMARKS\t\tATTENDENCE\n");
    printf("-----------------------------------------------------------------------------------\n");

    for (int i = 0; i < n; i++) {
        if (all || db[i].id == atoi(t) || strstr(db[i].name, t)) {
            // 2. Print the data separated by tabs
            printf("%d\t%s\t\t%.1f\t\t%.1f\n", db[i].id, db[i].name, db[i].m, db[i].a);
        }
    }
}

int main() {
    int c; rw(0);
    printf("\n******************************************************************\n");
    printf("--------------STUDENT RECORD MANAGEMENT SYSTEM--------------------\n");
    printf("*******************************************************************\n");
    while (printf("\n1.Add\n2.Disp\n3.Search\n4.Exit\n") && scanf("%d", &c) && c != 4) {
        if (c == 1) add();
        else if (c == 2) find(1);
        else if (c == 3) find(0);
    }
    rw(1); return 0;
}
