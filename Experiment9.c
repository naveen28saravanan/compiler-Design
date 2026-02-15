#include <stdio.h>
#include <string.h>

#define SIZE 100

int main() {

    char non_terminal;
    int num;

    char production[10][SIZE];
    char alpha[SIZE], beta[SIZE];

    printf("Enter Number of Productions: ");
    scanf("%d", &num);

    printf("Enter the grammar (Example: E->E-A|T):\n");

    for(int i = 0; i < num; i++) {
        scanf("%s", production[i]);
    }

    for(int i = 0; i < num; i++) {

        printf("\nGRAMMAR: %s", production[i]);

        non_terminal = production[i][0];

        // Check for immediate left recursion
        if(production[i][3] == non_terminal) {

            printf(" is left recursive.\n");

            // Extract alpha (after A->A)
            int j = 4, k = 0;
            while(production[i][j] != '|' && production[i][j] != '\0') {
                alpha[k++] = production[i][j++];
            }
            alpha[k] = '\0';

            // Extract beta (after |)
            if(production[i][j] == '|') {
                j++;
                k = 0;
                while(production[i][j] != '\0') {
                    beta[k++] = production[i][j++];
                }
                beta[k] = '\0';

                // Print grammar without left recursion
                printf("Grammar after removing left recursion:\n");

                printf("%c -> %s%c'\n", non_terminal, beta, non_terminal);
                printf("%c' -> %s%c' | e\n", non_terminal, alpha, non_terminal);

            } else {
                printf("Cannot be reduced (No beta production found).\n");
            }
        }
        else {
            printf(" is not left recursive.\n");
        }
    }

    return 0;
}
