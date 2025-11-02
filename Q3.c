#include <stdio.h>

#define ROWS 3
#define COLS 3

#define POWER 0
#define OVERLOAD 1
#define MAINTENANCE 2

void updateSector(int grid[ROWS][COLS], int row, int col, int flag, int set);
void querySector(int grid[ROWS][COLS], int row, int col);
void systemDiagnostic(int grid[ROWS][COLS]);

int main() {
    int grid[ROWS][COLS] = {0}; 
    int choice, row, col, flag, set;
    
    do {
        printf("\n===== Power Grid Monitoring System =====\n");
        printf("1. Update Sector Status\n");
        printf("2. Query Sector Status\n");
        printf("3. Run System Diagnostic\n");
        printf("4. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);
        
        switch(choice) {
            case 1:
                printf("Enter row (0-%d): ", ROWS-1);
                scanf("%d", &row);
                printf("Enter column (0-%d): ", COLS-1);
                scanf("%d", &col);
                
                printf("\nSelect flag to modify:\n");
                printf("0. Power Status\n");
                printf("1. Overload Warning\n");
                printf("2. Maintenance Required\n");
                printf("Enter flag: ");
                scanf("%d", &flag);
                
                printf("Enter 1 to SET or 0 to CLEAR: ");
                scanf("%d", &set);
                
                updateSector(grid, row, col, flag, set);
                break;
                
            case 2:
                printf("Enter row and column: ");
                scanf("%d %d", &row, &col);
                querySector(grid, row, col);
                break;
                
            case 3:
                systemDiagnostic(grid);
                break;
                
            case 4:
                printf("Exiting system...\n");
                break;
                
            default:
                printf("Invalid choice! Try again.\n");
        }
        
    } while(choice != 4);
    
    return 0;
}


void updateSector(int grid[ROWS][COLS], int row, int col, int flag, int set) {
    if(row < 0 || row >= ROWS || col < 0 || col >= COLS) {
        printf("Invalid coordinates!\n");
        return;
    }

    switch(set) {
        case 1:
            grid[row][col] |= (1 << flag);   
            printf("Flag %d SET at sector (%d,%d)\n", flag, row, col);
            break;
        case 0:
            grid[row][col] &= ~(1 << flag);  
            printf("Flag %d CLEARED at sector (%d,%d)\n", flag, row, col);
            break;
        default:
            printf("Invalid input! Enter 1 or 0.\n");
    }
}

void querySector(int grid[ROWS][COLS], int row, int col) {
    if(row < 0 || row >= ROWS || col < 0 || col >= COLS) {
        printf("Invalid coordinates!\n");
        return;
    }
    
    int value = grid[row][col];
    int power = (value >> POWER) & 1;
    int overload = (value >> OVERLOAD) & 1;
    int maintenance = (value >> MAINTENANCE) & 1;
    
    printf("\n--- Sector (%d,%d) Status ---\n", row, col);
    printf("Power: %s\n", power ? "ON" : "OFF");
    printf("Overload: %s\n", overload ? "YES" : "NO");
    printf("Maintenance: %s\n", maintenance ? "REQUIRED" : "NO");
}

void systemDiagnostic(int grid[ROWS][COLS]) {
    int i, j;
    int overloadCount = 0, maintenanceCount = 0;
    
    for(i = 0; i < ROWS; i++) {
        for(j = 0; j < COLS; j++) {
            if((grid[i][j] >> OVERLOAD) & 1)
                overloadCount++;
            if((grid[i][j] >> MAINTENANCE) & 1)
                maintenanceCount++;
        }
    }
    
    printf("\n--- System Diagnostic Report ---\n");
    printf("Total Overloaded Sectors: %d\n", overloadCount);
    printf("Total Under Maintenance: %d\n", maintenanceCount);
}
