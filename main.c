#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ALERTS 100

// Structure for Stock (Linked List node)
struct Stock {
    char name[30];
    float currentPrice;
    float threshold;
    struct Stock *next;
};

struct Stock *head = NULL; // Head of linked list

// Stack for alerts
char alertStack[MAX_ALERTS][100];
int top = -1;

// -------- Stack Operations --------
void pushAlert(char *alert) {
    if (top == MAX_ALERTS - 1) {
        printf("Alert stack full! Cannot add more alerts.\n");
        return;
    }
    strcpy(alertStack[++top], alert);
}

void popAlert() {
    if (top == -1)
        printf("No alerts to undo.\n");
    else
        printf("Undoing Alert: %s\n", alertStack[top--]);
}

void displayAlerts() {
    if (top == -1) {
        printf("No alerts triggered yet.\n");
        return;
    }
    printf("\n--- Alert History ---\n");
    for (int i = top; i >= 0; i--) {
        printf("%s\n", alertStack[i]);
    }
}

// -------- Linked List Operations --------
void addStock(char name[], float currentPrice, float threshold) {
    struct Stock *newStock = (struct Stock *)malloc(sizeof(struct Stock));
    strcpy(newStock->name, name);
    newStock->currentPrice = currentPrice;
    newStock->threshold = threshold;
    newStock->next = NULL;

    if (head == NULL)
        head = newStock;
    else {
        struct Stock *temp = head;
        while (temp->next != NULL)
            temp = temp->next;
        temp->next = newStock;
    }

    printf("Stock added successfully!\n");
}

void updatePrice(char name[], float newPrice) {
    struct Stock *temp = head;
    int found = 0;
    while (temp != NULL) {
        if (strcmp(temp->name, name) == 0) {
            found = 1;
            temp->currentPrice = newPrice;
            printf("Price updated for %s.\n", name);

            if (newPrice >= temp->threshold) {
                char alert[100];
                sprintf(alert, "ALERT: %s crossed threshold (%.2f)", temp->name, newPrice);
                pushAlert(alert);
                printf("%s\n", alert);
            } else {
                printf("Price below threshold: consider buying!\n");
            }
            break;
        }
        temp = temp->next;
    }
    if (!found)
        printf("Stock not found!\n");
}

void displayStocks() {
    if (head == NULL) {
        printf("No stocks available.\n");
        return;
    }

    printf("\n------------------------------------------------------------\n");
    printf("| %-20s | %-15s | %-15s |\n", "Stock Name", "Current Price", "Threshold");
    printf("------------------------------------------------------------\n");

    struct Stock *temp = head;
    while (temp != NULL) {
        printf("| %-20s | %-15.2f | %-15.2f |\n",
               temp->name, temp->currentPrice, temp->threshold);
        temp = temp->next;
    }

    printf("------------------------------------------------------------\n");
}

// -------- Main Program --------
int main() {
    int choice;
    char name[30];
    float price, threshold, newPrice;

    do {
        printf("\n===== STOCK PRICE ALERT SYSTEM =====\n");
        printf("1. Add New Stock\n");
        printf("2. Update Stock Price\n");
        printf("3. View All Stocks\n");
        printf("4. View Alert History\n");
        printf("5. Undo Last Alert\n");
        printf("6. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
        case 1:
            printf("Enter Stock Name: ");
            scanf("%s", name);
            printf("Enter Current Price: ");
            scanf("%f", &price);
            printf("Enter Threshold Price: ");
            scanf("%f", &threshold);
            addStock(name, price, threshold);
            break;

        case 2:
            printf("Enter Stock Name to Update: ");
            scanf("%s", name);
            printf("Enter New Price: ");
            scanf("%f", &newPrice);
            updatePrice(name, newPrice);
            break;

        case 3:
            displayStocks();
            break;

        case 4:
            displayAlerts();
            break;

        case 5:
            popAlert();
            break;

        case 6:
            printf("Exiting!\n");
            break;

        default:
            printf("Invalid choice! Try again.\n");
        }
    } while (choice != 6);

    return 0;
}
