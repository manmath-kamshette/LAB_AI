
#include <stdio.h>

struct Student {
    char name[20];
    int python, java, sql, ml;
};

struct Project {
    char name[30];
    int python, java, sql, ml;
};

struct Student students[4] = {
    {"Aman", 1, 0, 0, 0},
    {"Rahul", 0, 1, 1, 0},
    {"Neha", 1, 0, 0, 1},
    {"Priya", 0, 1, 1, 1}
};

struct Project projects[2] = {
    {"AI Project", 1, 0, 0, 1},
    {"Database Project", 0, 1, 1, 0}
};

int used[4] = {0};
int allocation[2][4] = {0};

int checkSkills(int p, int s) {
    if (projects[p].python && !students[s].python)
        return 0;
    if (projects[p].java && !students[s].java)
        return 0;
    if (projects[p].sql && !students[s].sql)
        return 0;
    if (projects[p].ml && !students[s].ml)
        return 0;

    return 1;
}

int solve(int p) {

    if (p == 2)
        return 1;

    for (int s = 0; s < 4; s++) {

        if (used[s] == 0 && checkSkills(p, s)) {

            printf("Trying %s for %s\n",
                   students[s].name, projects[p].name);

            used[s] = 1;
            allocation[p][s] = 1;

            if (solve(p + 1))
                return 1;

            // BACKTRACKING
            printf("Backtracking: Removing %s from %s\n",
                   students[s].name, projects[p].name);

            used[s] = 0;
            allocation[p][s] = 0;
        }
    }

    return 0;
}

int main() {

    if (solve(0)) {

        printf("\nValid Allocation Found!\n");

        for (int p = 0; p < 2; p++) {
            printf("\n%s:\n", projects[p].name);

            for (int s = 0; s < 4; s++) {
                if (allocation[p][s])
                    printf("%s\n", students[s].name);
            }
        }

    } else {
        printf("No valid allocation possible.\n");
    }

    return 0;
}
