#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>

typedef struct {
    int id;
    char fullName[100];
    char batch[32];
    char membership[16];
    char registrationDate[11];
    char dob[11];
    char interest[8];
} Student;

typedef struct {
    Student *arr;
    size_t size;
    size_t capacity;
} DB;

static void fatal(const char *msg) {
    perror(msg);
    exit(EXIT_FAILURE);
}

void initDB(DB *db) {
    db->size = 0;
    db->capacity = 4;
    db->arr = malloc(db->capacity * sizeof(Student));
    if (!db->arr) fatal("malloc");
}

void freeDB(DB *db) {
    if (!db) return;
    free(db->arr);
    db->arr = NULL;
    db->size = 0;
    db->capacity = 0;
}

void ensureCapacity(DB *db, size_t min_size) {
    size_t newcap;
    Student *tmp;
    if (db->capacity >= min_size) return;
    newcap = db->capacity ? db->capacity : 1;
    while (newcap < min_size) newcap *= 2;
    tmp = realloc(db->arr, newcap * sizeof(Student));
    if (!tmp) fatal("realloc");
    db->arr = tmp;
    db->capacity = newcap;
}

int loadDatabase(DB *db, const char *filename) {
    FILE *f;
    Student temp;
    f = fopen(filename, "rb");
    if (!f) {
        if (errno == ENOENT) return 0;
        perror("Error opening file");
        return -1;
    }
    db->size = 0;
    while (fread(&temp, sizeof(Student), 1, f) == 1) {
        ensureCapacity(db, db->size + 1);
        db->arr[db->size++] = temp;
    }
    if (ferror(f)) {
        perror("Read error");
        fclose(f);
        return -1;
    }
    fclose(f);
    return 0;
}

int saveDatabase(const DB *db, const char *filename) {
    FILE *f;
    size_t written;
    f = fopen(filename, "wb");
    if (!f) {
        perror("Write error");
        return -1;
    }
    if (db->size > 0) {
        written = fwrite(db->arr, sizeof(Student), db->size, f);
        if (written != db->size) {
            perror("Write error");
            fclose(f);
            return -1;
        }
    }
    if (fclose(f) != 0) {
        perror("Close error");
        return -1;
    }
    return 0;
}

int findStudentIndex(const DB *db, int studentID) {
    size_t i;
    for (i = 0; i < db->size; i++) {
        if (db->arr[i].id == studentID) return (int)i;
    }
    return -1;
}

int addStudent(DB *db, Student s, const char *filename) {
    if (findStudentIndex(db, s.id) != -1) {
        printf("ID exists.\n");
        return -1;
    }
    ensureCapacity(db, db->size + 1);
    db->arr[db->size++] = s;
    if (saveDatabase(db, filename) != 0) {
        printf("Save failed.\n");
        return -1;
    }
    return 0;
}

int updateStudent(DB *db, int studentID) {
    int idx;
    char input[128];
    idx = findStudentIndex(db, studentID);
    if (idx == -1) {
        printf("Not found.\n");
        return -1;
    }

    printf("Found: %d - %s\n", db->arr[idx].id, db->arr[idx].fullName);
    printf("Current batch: %s\n", db->arr[idx].batch);
    printf("Current membership: %s\n", db->arr[idx].membership);

    printf("New batch (Enter to keep): ");
    if (!fgets(input, sizeof(input), stdin)) return -1;
    if (input[0] != '\n') {
        input[strcspn(input, "\n")] = '\0';
        strncpy(db->arr[idx].batch, input, 31);
        db->arr[idx].batch[31] = '\0';
    }

    printf("New membership (Enter to keep): ");
    if (!fgets(input, sizeof(input), stdin)) return -1;
    if (input[0] != '\n') {
        input[strcspn(input, "\n")] = '\0';
        strncpy(db->arr[idx].membership, input, 15);
        db->arr[idx].membership[15] = '\0';
    }

    if (saveDatabase(db, "members.dat") != 0) {
        printf("Save failed.\n");
        return -1;
    }
    printf("Updated.\n");
    return 0;
}

int deleteStudent(DB *db, int studentID) {
    int idx;
    size_t i;
    Student *tmp;
    idx = findStudentIndex(db, studentID);
    if (idx == -1) {
        printf("Not found.\n");
        return -1;
    }

    for (i = idx; i + 1 < db->size; i++) {
        db->arr[i] = db->arr[i + 1];
    }
    db->size--;

    if (db->capacity > 8 && db->size * 4 < db->capacity) {
        size_t newcap = db->capacity / 2;
        tmp = realloc(db->arr, newcap * sizeof(Student));
        if (tmp) {
            db->arr = tmp;
            db->capacity = newcap;
        }
    }

    if (saveDatabase(db, "members.dat") != 0) {
        printf("Save failed.\n");
        return -1;
    }

    printf("Deleted.\n");
    return 0;
}

void displayAll(const DB *db) {
    size_t i;
    if (db->size == 0) {
        printf("No records.\n");
        return;
    }
    for (i = 0; i < db->size; i++) {
        Student *s = &((DB*)db)->arr[i];
        printf("ID: %d\nName: %s\nBatch: %s\nMembership: %s\nRegDate: %s\nDOB: %s\nInterest: %s\n\n",
               s->id, s->fullName, s->batch, s->membership, s->registrationDate, s->dob, s->interest);
    }
}

void batchReport(const DB *db, const char *batchFilter, const char *interestFilter) {
    size_t i;
    int found = 0;

    for (i = 0; i < db->size; i++) {
        Student *s = &((DB*)db)->arr[i];
        if (strcasecmp(s->batch, batchFilter) != 0) continue;

        if (strcasecmp(interestFilter, "Any") != 0) {
            if (strcasecmp(s->interest, interestFilter) != 0 &&
                !(strcasecmp(s->interest, "Both") == 0 &&
                  (strcasecmp(interestFilter, "IEEE") == 0 ||
                   strcasecmp(interestFilter, "ACM") == 0)))
                continue;
        }

        printf("ID: %d  Name: %s  Membership: %s  RegDate: %s\n",
               s->id, s->fullName, s->membership, s->registrationDate);
        found = 1;
    }

    if (!found) printf("No records.\n");
}

void readLineTrim(char *buf, size_t bufsz) {
    if (!fgets(buf, (int)bufsz, stdin)) {
        buf[0] = '\0';
        return;
    }
    buf[strcspn(buf, "\n")] = '\0';
}

int readInt(void) {
    char buf[64];
    readLineTrim(buf, sizeof(buf));
    return atoi(buf);
}

int simpleDateValid(const char *d) {
    if (strlen(d) != 10) return 0;
    if (d[4] != '-' || d[7] != '-') return 0;
    return 1;
}

int main(void) {
    DB db;
    Student s;
    char batchFilter[32];
    char interestFilter[8];
    int choice;
    int id;

    initDB(&db);

    loadDatabase(&db, "members.dat");

    while (1) {
        printf("\n1) Register\n2) Update\n3) Delete\n4) View all\n5) Batch report\n6) Exit\nChoose: ");
        choice = readInt();

        if (choice == 1) {
            printf("Enter ID: ");
            s.id = readInt();

            if (findStudentIndex(&db, s.id) != -1) {
                printf("ID exists.\n");
                continue;
            }

            printf("Full name: ");
            readLineTrim(s.fullName, sizeof(s.fullName));

            printf("Batch: ");
            readLineTrim(s.batch, sizeof(s.batch));

            printf("Membership: ");
            readLineTrim(s.membership, sizeof(s.membership));

            printf("Reg date YYYY-MM-DD: ");
            readLineTrim(s.registrationDate, sizeof(s.registrationDate));

            printf("DOB YYYY-MM-DD: ");
            readLineTrim(s.dob, sizeof(s.dob));

            printf("Interest: ");
            readLineTrim(s.interest, sizeof(s.interest));

            addStudent(&db, s, "members.dat");
        }

        else if (choice == 2) {
            printf("Enter ID: ");
            id = readInt();
            updateStudent(&db, id);
        }

        else if (choice == 3) {
            printf("Enter ID: ");
            id = readInt();
            deleteStudent(&db, id);
        }

        else if (choice == 4) {
            displayAll(&db);
        }

        else if (choice == 5) {
            printf("Batch: ");
            readLineTrim(batchFilter, sizeof(batchFilter));
            printf("Interest (IEEE/ACM/Both/Any): ");
            readLineTrim(interestFilter, sizeof(interestFilter));
            if (strlen(interestFilter) == 0) strcpy(interestFilter, "Any");
            batchReport(&db, batchFilter, interestFilter);
        }

        else if (choice == 6) {
            saveDatabase(&db, "members.dat");
            break;
        }

        else {
            printf("Invalid.\n");
        }
    }

    freeDB(&db);
    return 0;
}
