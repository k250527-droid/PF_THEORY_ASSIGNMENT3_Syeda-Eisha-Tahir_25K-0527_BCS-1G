#include <stdio.h>
#include<string.h>

struct Book {
    int id;
    int popularity;
    int lastUsed;
};

int main() {
    int capacity, Q;
    scanf("%d %d", &capacity, &Q);
    
    struct Book shelf[100];
    int size = 0;
    int time = 0, i;
    
    while (Q--) {
        char choice[10];
        scanf("%s", choice);
        if (strcmp(choice, "ADD")==0) {
            int id, pop;
            scanf("%d %d", &id, &pop);
            time++;
            int found = -1;
            for (i = 0; i < size; i++) {
                if (shelf[i].id == id) {
                    found = i;
                    break;
                }
            }
            if (found != -1) {
                shelf[found].popularity = pop;
                shelf[found].lastUsed = time;
            }
            else {
                if (size < capacity) {
                    shelf[size].id = id;
                    shelf[size].popularity = pop;
                    shelf[size].lastUsed = time;
                    size++;
                }
                else {
                    int least = 0;
                    for (i = 1; i < size; i++) {
                        if (shelf[i].lastUsed < shelf[least].lastUsed) {
                            least = i;
                        }
                    }
                    shelf[least].id = id;
                    shelf[least].popularity = pop;
                    shelf[least].lastUsed = time;
                }
            }
        }
        else if (strcmp(choice, "ACCESS")==0) {
            int id;
            scanf("%d", &id);
            time++;
            int found = -1;
            for (i = 0; i < size; i++) {
                if (shelf[i].id == id) {
                    found = i;
                    break;
                }
            }
            if (found == -1) {
                printf("-1\n");
            }
            else {
                printf("%d\n", shelf[found].popularity);
                shelf[found].lastUsed = time;
            }
        }
    }
    
    return 0;
}

