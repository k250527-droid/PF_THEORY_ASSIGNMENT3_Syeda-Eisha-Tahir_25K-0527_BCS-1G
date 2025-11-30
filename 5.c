#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    char **buffer;
    int count;
    int limit;
} TextEditor;

void stop(const char *msg) {
    perror(msg);
    exit(1);
}

TextEditor createEditor() {
    TextEditor ed;
    ed.count = 0;
    ed.limit = 2;
    ed.buffer = malloc(ed.limit * sizeof(char*));
    if (!ed.buffer) stop("Malloc Failed");
    return ed;
}

void expand(TextEditor *ed) {
    if (ed->count >= ed->limit) {
        ed->limit *= 2;
        char **temp = realloc(ed->buffer, ed->limit * sizeof(char*));
        if (!temp) stop("Realloc Failed");
        ed->buffer = temp;
    }
}

void addLine(TextEditor *ed, int pos, const char *txt) {
    if (pos < 0 || pos > ed->count) {
        printf("Invalid position\n");
        return;
    }
    expand(ed);
    int i;
    for (i = ed->count; i > pos; i--) {
        ed->buffer[i] = ed->buffer[i - 1];
    }
    ed->buffer[pos] = malloc(strlen(txt) + 1);
    if (!ed->buffer[pos]) stop("Line Allocation Failed");
    strcpy(ed->buffer[pos], txt);
    ed->count++;
}

void removeLine(TextEditor *ed, int pos) {
    if (pos < 0 || pos >= ed->count) {
        printf("Invalid position\n");
        return;
    }
    free(ed->buffer[pos]);
    int i;
    for (i = pos; i < ed->count - 1; i++) {
        ed->buffer[i] = ed->buffer[i + 1];
    }
    ed->count--;
}

void showLines(TextEditor *ed) {
    if (ed->count == 0) {
        printf("No lines available\n");
        return;
    }
    int i;
    for (i = 0; i < ed->count; i++) {
        printf("%d: %s", i, ed->buffer[i]);
    }
}

void fitMemory(TextEditor *ed) {
    char **temp = realloc(ed->buffer, ed->count * sizeof(char*));
    if (!temp && ed->count > 0) stop("Shrink Failed");
    ed->buffer = temp;
    ed->limit = ed->count;
}

void saveFile(TextEditor ed, const char *fname) {
    FILE *fp = fopen(fname, "w");
    if (!fp) stop("File Save Error");
    int i;
    for (i = 0; i < ed.count; i++) {
        fprintf(fp, "%s", ed.buffer[i]);
    }
    fclose(fp);
}

void loadFile(TextEditor *ed, const char *fname) {
    FILE *fp = fopen(fname, "r");
    if (!fp) stop("File Load Error");

    char line[1000];
    while (fgets(line, sizeof(line), fp)) {
        addLine(ed, ed->count, line);
    }

    fclose(fp);
}

void release(TextEditor *ed) {
    int i;
    for (i = 0; i < ed->count; i++) free(ed->buffer[i]);
    free(ed->buffer);
}

int main() {
    TextEditor ed = createEditor();
    int choice, pos;
    char line[1000], filename[100];

    while (1) {
        printf("\n--- TEXT EDITOR ---\n");
        printf("1. Insert a line\n");
        printf("2. Delete a line\n");
        printf("3. Show all lines\n");
        printf("4. Shrink memory\n");
        printf("5. Save to file\n");
        printf("6. Load from file\n");
        printf("7. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);
        getchar();

        if (choice == 1) {
            printf("Enter position: ");
            scanf("%d", &pos);
            getchar();
            printf("Enter text: ");
            fgets(line, sizeof(line), stdin);
            addLine(&ed, pos, line);

        } else if (choice == 2) {
            printf("Enter index to delete: ");
            scanf("%d", &pos);
            removeLine(&ed, pos);

        } else if (choice == 3) {
            showLines(&ed);

        } else if (choice == 4) {
            fitMemory(&ed);
            printf("Memory reduced.\n");

        } else if (choice == 5) {
            printf("Enter filename: ");
            scanf("%s", filename);
            saveFile(ed, filename);
            printf("Saved.\n");

        } else if (choice == 6) {
            printf("Enter filename: ");
            scanf("%s", filename);
            loadFile(&ed, filename);
            printf("Loaded.\n");

        } else if (choice == 7) {
            release(&ed);
            break;

        } else {
            printf("Invalid choice\n");
        }
    }
    return 0;
}
