#include <stdio.h>
#define POWER 0        // Bit 0 Power ON/OFF
#define OVERLOAD 1     // Bit 1 Overload Warning
#define MAINTENANCE 2  // Bit 2 Maintenance Required

void setFlag(int grid[][10], int row, int col, int bit);
void clearFlag(int grid[][10], int row, int col, int bit);
int checkFlag(int value, int bit);
void querySector(int grid[][10], int row, int col);
void systemDiagnostic(int grid[][10], int rows, int cols);
int main() {
    int rows, cols;
    int grid[10][10] = {0}; // Initialize all sectors to 0 (all flags off)

    printf("Enter number of rows in the grid (max 10): ");
    scanf("%d", &rows);
    printf("Enter number of columns in the grid (max 10): ");
    scanf("%d", &cols);

    int choice;
    while (1) {
        printf("\n   IESCO Power Grid Monitoring System    \n");
        printf("1. Update Sector Status\n");
        printf("2. Query Sector Status\n");
        printf("3. Run System Diagnostic\n");
        printf("4. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        if (choice == 1) {
            int r, c, flag;
            char action;
            printf("Enter row (0-%d): ", rows - 1);
            scanf("%d", &r);
            printf("Enter column (0-%d): ", cols - 1);
            scanf("%d", &c);
            printf("Select flag to modify:\n");
            printf("0 - Power, 1 - Overload, 2 - Maintenance\n");
            printf("Enter flag number: ");
            scanf("%d", &flag);
            printf("Set or Clear? (s/c): ");
            scanf(" %c", &action); 

            if (action == 's')
                setFlag(grid, r, c, flag);
            else if (action == 'c')
                clearFlag(grid, r, c, flag);
            else
                printf("Invalid action!\n");
        }

        else if (choice == 2) {
            int r, c;
            printf("Enter row: ");
            scanf("%d", &r);
            printf("Enter column: ");
            scanf("%d", &c);
            querySector(grid, r, c);
        }

        else if (choice == 3) {
            systemDiagnostic(grid, rows, cols);
        }

        else if (choice == 4) {
            printf("Exiting system...\n");
            break;
        }

        else {
            printf("Invalid choice! Try again.\n");
        }
    }

    return 0;
}
// Set a specific flag (turn bit ON)
void setFlag(int grid[][10], int row, int col, int bit) {
    grid[row][col] |= (1 << bit);
}
// Clear a specific flag (turn bit OFF)
void clearFlag(int grid[][10], int row, int col, int bit) {
    grid[row][col] &= ~(1 << bit);
}
// Check if a bit is set (returns 1 if ON, else 0)
int checkFlag(int value, int bit) {
    return (value >> bit) & 1;
}
// Display sector status
void querySector(int grid[][10], int row, int col) {
    int val = grid[row][col];
    printf("\n Sector (%d, %d) Status \n", row, col);
    printf("Power: %s\n", checkFlag(val, POWER) ? "ON" : "OFF");
    printf("Overload: %s\n", checkFlag(val, OVERLOAD) ? "YES" : "NO");
    printf("Maintenance Required: %s\n", checkFlag(val, MAINTENANCE) ? "YES" : "NO");
}
// Run diagnostic: count overloaded and maintenance sectors
void systemDiagnostic(int grid[][10], int rows, int cols) {
    int overloadCount = 0, maintenanceCount = 0, r, c;

    for (r = 0; r < rows; r++) {
        for (c = 0; c < cols; c++) {
            int val = grid[r][c];
            if (checkFlag(val, OVERLOAD))
                overloadCount++;
            if (checkFlag(val, MAINTENANCE))
                maintenanceCount++;
        }
    }

    printf("\n   System Diagnostic Report    \n");
    printf("Total Overloaded Sectors: %d\n", overloadCount);
    printf("Total Sectors Requiring Maintenance: %d\n", maintenanceCount);
}

