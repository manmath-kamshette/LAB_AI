
#include <stdio.h>

#define maxx 20
#define MAX_GROUP 4

struct student {
    char name[20];
    int java, python, ML, SQL;
};

struct project {
    char projectName[30];
    int java, python, ML, SQL;
};

struct student students[maxx];
struct project projects[maxx];

int used[maxx];
int allocation[maxx][maxx];

int n, m;

// Check whether a group satisfies project requirements
int checkSkills(int p, int group[]) {

    int java = 0, python = 0, ML = 0, SQL = 0;

    for(int i = 0; i < n; i++) {

        if(group[i] == 1) {

            if(students[i].java)
                java = 1;

            if(students[i].python)
                python = 1;

            if(students[i].ML)
                ML = 1;

            if(students[i].SQL)
                SQL = 1;
        }
    }

    if(projects[p].java && !java)
        return 0;

    if(projects[p].python && !python)
        return 0;

    if(projects[p].ML && !ML)
        return 0;

    if(projects[p].SQL && !SQL)
        return 0;

    return 1;
}

int solve();


// Generate possible student groups using backtracking
int generateGroups(int p, int start, int count, int group[]) {

    // Check whether the current group is valid
    if(count >= 1 && count <= MAX_GROUP) {

        if(checkSkills(p, group)) {

            // Save the current group
            for(int i = 0; i < n; i++) {
                allocation[p][i] = group[i];
            }

            // Mark selected students as used
            for(int i = 0; i < n; i++) {
                if(group[i])
                    used[i] = 1;
            }

            // Move to the next project
            if(solve(p + 1))
                return 1;

            // Backtrack if later allocation fails
            for(int i = 0; i < n; i++) {

                if(group[i])
                    used[i] = 0;

                allocation[p][i] = 0;
            }
        }
    }

    // Maximum group size reached
    if(count == MAX_GROUP)
        return 0;

    // Try adding another student
    for(int i = start; i < n; i++) {

        if(used[i] == 0) {

            group[i] = 1;

            if(generateGroups(p, i + 1, count + 1, group))
                return 1;

            group[i] = 0;
        }
    }

    return 0;
}


// CSP backtracking function
int solve(int p) {

    // All projects have been assigned
    if(p == m)
        return 1;

    int group[maxx] = {0};

    return generateGroups(p, 0, 0, group);
}


int main() {

    printf("Enter the number of students: ");
    scanf("%d", &n);

    if(n < 1 || n > maxx) {
        printf("Invalid number of students!");
        return 0;
    }

    for(int i = 0; i < n; i++) {

        printf("\nEnter the name of student: ");
        scanf("%19s", students[i].name);

        printf("-- Enter skills (Yes: 1, No: 0) --\n");

        printf("Python: ");
        scanf("%d", &students[i].python);

        printf("Java: ");
        scanf("%d", &students[i].java);

        printf("ML: ");
        scanf("%d", &students[i].ML);

        printf("SQL: ");
        scanf("%d", &students[i].SQL);
    }

    printf("\nEnter the number of projects: ");
    scanf("%d", &m);

    if(m < 1 || m > maxx || m > n) {
        printf("Invalid number of projects!");
        return 0;
    }

    for(int i = 0; i < m; i++) {

        printf("\nEnter the name of project: ");
        scanf("%29s", projects[i].projectName);

        printf("-- Enter required skills (Yes: 1, No: 0) --\n");

        printf("Python: ");
        scanf("%d", &projects[i].python);

        printf("Java: ");
        scanf("%d", &projects[i].java);

        printf("ML: ");
        scanf("%d", &projects[i].ML);

        printf("SQL: ");
        scanf("%d", &projects[i].SQL);
    }

    // Start CSP backtracking
    if(solve(0)) {

        printf("\n--- Successfully allocated all projects ---\n");

        for(int i = 0; i < m; i++) {

            printf("\nProject: %s\n", projects[i].projectName);

            printf("Assigned students:\n");

            for(int j = 0; j < n; j++) {

                if(allocation[i][j] == 1) {

                    printf("- %s\n", students[j].name);
                }
            }
        }
    }

    else {

        printf("\nProject allocation unsuccessful!");
        printf("\nNo valid group allocation found.");
    }

    return 0;
}
