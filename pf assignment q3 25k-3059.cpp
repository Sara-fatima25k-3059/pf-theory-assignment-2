#include <stdio.h>

int rows = 3;
int cols = 3;

int grid[3][3] = {0};  

void updateSector(int grid[3][3], int row, int col, int bit, int value) {
    if (value == 1) {
        grid[row][col] |= (1 << bit);   
    } else {
        grid[row][col] &= ~(1 << bit);  
    }
}
void querySector(int grid[3][3], int row, int col) {
    int sector = grid[row][col];
    printf("\nSector (%d,%d) Status:\n", row, col);
    printf("Power: %s\n", (sector & 1) ? "ON" : "OFF");
    printf("Overload: %s\n", (sector & (1 << 1)) ? "YES" : "NO");
    printf("Maintenance Required: %s\n", (sector & (1 << 2)) ? "YES" : "NO");
}
void runDiagnostic(int grid[3][3]) {
    int overloaded = 0, maintenance = 0;
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            if (grid[i][j] & (1 << 1)) overloaded++;
            if (grid[i][j] & (1 << 2)) maintenance++;
        }
    }
    printf("\nSystem Diagnostic Report:\n");
    printf("Sectors Overloaded: %d\n", overloaded);
    printf("Sectors Requiring Maintenance: %d\n", maintenance);
}
int main() {
    int choice, row, col, bit, value;

    while (1) {
        printf("\n--- IESCO Grid Monitoring ---\n");
        printf("1. Update Sector Status\n");
        printf("2. Query Sector Status\n");
        printf("3. Run System Diagnostic\n");
        printf("4. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                printf("Enter row and column (0-%d, 0-%d): ", rows-1, cols-1);
                scanf("%d %d", &row, &col);
                printf("Select status to update: 0-Power, 1-Overload, 2-Maintenance: ");
                scanf("%d", &bit);
                printf("Enter value (1=ON/YES, 0=OFF/NO): ");
                scanf("%d", &value);
                updateSector(grid, row, col, bit, value);
                break;

            case 2:
                printf("Enter row and column to query (0-%d, 0-%d): ", rows-1, cols-1);
                scanf("%d %d", &row, &col);
                querySector(grid, row, col);
                break;

            case 3:
                runDiagnostic(grid);
                break;

            case 4:
                printf("Exiting program.\n");
                return 0;

            default:
                printf("Invalid choice! Try again.\n");
        }
    }
}

