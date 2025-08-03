#include <stdio.h>
#include <stdlib.h>
#include <unistd.h> // For sleep() on Linux/Mac
#ifdef _WIN32
#include <windows.h>
#define SLEEP(x) Sleep(x * 1000)
#else
#define SLEEP(x) sleep(x)
#endif

#define MAX_FLOORS 5

int current_floor = 0;
int emergency_stop = 0;

void displayStatus(int target_floor) {
    if (emergency_stop) {
        printf("🚨 Elevator stopped at floor %d due to emergency!\n", current_floor);
        return;
    }

    printf("🔘 Current Floor: %d\n", current_floor);

    if (current_floor < target_floor)
        printf("⬆️ Moving Up to Floor %d...\n", target_floor);
    else if (current_floor > target_floor)
        printf("⬇️ Moving Down to Floor %d...\n", target_floor);
    else
        printf("✅ Elevator already at Floor %d\n", current_floor);
}

void moveToFloor(int target_floor) {
    if (target_floor < 0 || target_floor >= MAX_FLOORS) {
        printf("❌ Invalid floor. Please select between 0 and %d\n", MAX_FLOORS - 1);
        return;
    }

    displayStatus(target_floor);

    while (current_floor != target_floor && !emergency_stop) {
        SLEEP(1);
        if (current_floor < target_floor)
            current_floor++;
        else if (current_floor > target_floor)
            current_floor--;

        printf("🏢 Reached Floor: %d\n", current_floor);
    }

    if (!emergency_stop)
        printf("🟢 Doors opening at Floor %d\n", current_floor);
}

void resetElevator() {
    emergency_stop = 0;
    printf("✅ Elevator reset. Ready to operate.\n");
}

int main() {
    int choice, floor;

    printf("🛗 Elevator Control System Simulation\n");

    while (1) {
        printf("\nMenu:\n");
        printf("1. Select Floor (0 to %d)\n", MAX_FLOORS - 1);
        printf("2. Emergency Stop\n");
        printf("3. Reset Elevator\n");
        printf("4. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                if (emergency_stop) {
                    printf("🚨 Cannot move. Elevator is in emergency stop mode.\n");
                    break;
                }
                printf("Enter target floor: ");
                scanf("%d", &floor);
                moveToFloor(floor);
                break;
            case 2:
                emergency_stop = 1;
                printf("🚨 Emergency stop activated!\n");
                break;
            case 3:
                resetElevator();
                break;
            case 4:
                printf("👋 Exiting simulation.\n");
                exit(0);
            default:
                printf("❌ Invalid choice.\n");
        }
    }

    return 0;
}
