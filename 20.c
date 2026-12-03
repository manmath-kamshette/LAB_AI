#include <stdio.h>

#define LOCATIONS 10
#define VEHICLES 5

// Vehicle carrying capacities (kg)
int capacity[VEHICLES] = {100, 150, 120, 100, 130};

// Delivery weights (kg)
int weight[LOCATIONS] = {
    30, 40, 50, 20, 60,
    25, 35, 45, 30, 40
};

// Delivery time windows (24-hour format)
int startTime[LOCATIONS] = {
    9, 10, 13, 14, 9,
    11, 13, 15, 10, 14
};

int endTime[LOCATIONS] = {
    11, 12, 15, 16, 11,
    13, 15, 17, 12, 16
};

// Vehicle delivery time slots
int vehicleStart[VEHICLES] = {
    9, 10, 13, 14, 9
};

int vehicleEnd[VEHICLES] = {
    17, 17, 17, 17, 17
};

// Current vehicle assignments
int assignment[LOCATIONS];

// Current load of each vehicle
int currentLoad[VEHICLES];

// Check constraints
int isValid(int location, int vehicle) {

    // Check capacity constraint
    if (currentLoad[vehicle] + weight[location]
        > capacity[vehicle]) {
        return 0;
    }

    // Check delivery time constraint
    if (startTime[location] < vehicleStart[vehicle] ||
        endTime[location] > vehicleEnd[vehicle]) {
        return 0;
    }

    return 1;
}

// Backtracking search
int backtracking(int location) {

    // All locations assigned
    if (location == LOCATIONS) {
        return 1;
    }

    // Try all vehicles
    for (int v = 0; v < VEHICLES; v++) {

        if (isValid(location, v)) {

            // Assign location to vehicle
            assignment[location] = v;

            // Update vehicle load
            currentLoad[v] += weight[location];

            // Recursively assign next location
            if (backtracking(location + 1)) {
                return 1;
            }

            // Backtrack: undo assignment
            currentLoad[v] -= weight[location];
            assignment[location] = -1;
        }
    }

    return 0;
}

int main() {

    // Initialize assignments
    for (int i = 0; i < LOCATIONS; i++) {
        assignment[i] = -1;
    }

    // Initialize vehicle loads
    for (int i = 0; i < VEHICLES; i++) {
        currentLoad[i] = 0;
    }

    printf("CSP Delivery Assignment System\n\n");

    if (backtracking(0)) {

        printf("Valid Delivery Assignment Found!\n\n");

        for (int i = 0; i < LOCATIONS; i++) {
            printf("Location L%d -> Vehicle V%d\n",
                   i + 1, assignment[i] + 1);
        }

        printf("\nVehicle Load Details:\n");

        for (int i = 0; i < VEHICLES; i++) {
            printf("Vehicle V%d: %d / %d kg\n",
                   i + 1, currentLoad[i], capacity[i]);
        }

    } else {
        printf("No valid assignment found!\n");
    }

    return 0;
}
