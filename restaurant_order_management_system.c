#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_orders 200

struct Order {
    int id;
    int tableNumber;
    char mealName[50];
    char orderDate[20];
    char status[20];
    int price;
};

void saveOrdersToFile(struct Order orders[], int num_orders, const char*filename);
void menu(struct Order orders[], int *num_orders);
void addNewOrder(struct Order orders[], int *num_orders);
void updateOrder(struct Order orders[], int num_orders);
void searchByMeal(struct Order orders[], int num_orders);
void searchByDate(struct Order orders[], int num_orders);
void listInProgress(struct Order orders[], int num_orders);
int calculateRevenueCompleted(struct Order orders[], int index);
int calculateRevenueAll(struct Order orders[], int index);
void totalRevenue(struct Order orders[], int num_orders);
void listAllOrders(struct Order orders[], int num_orders);


int main() 
{
    struct Order orders[MAX_orders];
    int num_orders = 0; 
    FILE *fp;
    char filename[] = "orders.txt";
    char line[200];
    char *token;
    int i;

    fp = fopen(filename, "r");
    if (fp == NULL) 
	{
        printf("Error: could not open file %s\n", filename);
        return 1;
    }

    while (fgets(line, 200, fp) != NULL) 
	{
        token = strtok(line, ",");
        orders[num_orders].id=atoi(token);
        token = strtok(NULL, ",");
        orders[num_orders].tableNumber=atoi(token);     
        token = strtok(NULL, ",");
        strcpy(orders[num_orders].mealName, token);
		token = strtok(NULL, ",");
        strcpy(orders[num_orders].orderDate, token);        
        token = strtok(NULL, ",");
        strcpy(orders[num_orders].status, token);
        token = strtok(NULL, ",");        
        orders[num_orders].price=atoi(token);
        token = strtok(NULL, ",");
        num_orders++;
    }

    fclose(fp);
	menu(orders, &num_orders);
    return 0;
}

void saveOrdersToFile(struct Order orders[], int num_orders, const char*filename) 
{
    FILE *fp=fopen(filename, "w");
    if(fp==NULL) 
	{
        printf("Error: could not open file %s for writing.\n", filename);
        return;
    }

    int i;
	for(i=0;i<num_orders;i++) 
	{
        fprintf(fp, "%d,%d,%s,%s,%s,%d\n",
            orders[i].id,
            orders[i].tableNumber,
            orders[i].mealName,
            orders[i].orderDate,
            orders[i].status,
            orders[i].price
        );
    }

    fclose(fp);
    printf("Orders saved to file successfully.\n");
}

void menu(struct Order orders[], int *num_orders)
{
	
	while(1)
	{
		printf("\n--MENU--");
        printf("\n1-Add a new order");
        printf("\n2-Update an order");
        printf("\n3-Search the order by meal name");
        printf("\n4-Search the order by date");
        printf("\n5-List the orders in progress");
        printf("\n6-List the restaurant's total revenue");
        printf("\n7-List all orders");
        printf("\n0-Exit");
	
		int choice,result;
		printf("\n\nEnter your choice(0-7): ");
		result=scanf("%d", &choice);
	
		if(result!=1 || choice<0 || choice>7) 
		{
    		printf("\nInvalid input. Please enter a number between 0 and 7.\n");
    		while (getchar() != '\n');
    		continue;
		}

			
		switch (choice) 
		{
			case 1:
				addNewOrder(orders, num_orders);
				break;
			case 2:
				updateOrder(orders, *num_orders);
				break;
			case 3:
				searchByMeal(orders, *num_orders);
				break;
			case 4:
				searchByDate(orders, *num_orders);
				break;
			case 5:
				listInProgress(orders, *num_orders);
				break;
			case 6:
				totalRevenue(orders, *num_orders);
				break;
			case 7:
				listAllOrders(orders, *num_orders);
				break;
	        case 0:
                printf("Saving orders to file before exit...\n");
    			saveOrdersToFile(orders, *num_orders, "orders.txt");
    			printf("Exiting program...\n");
				return;
		}		
	}
}

void addNewOrder(struct Order orders[], int *num_orders) 

{
    struct Order newOrder;

    printf("Enter order ID: ");
    scanf("%d", &newOrder.id);
    getchar();

    printf("Enter table ID: ");
    scanf("%d", &newOrder.tableNumber);
    getchar();

    printf("Enter meal name: ");
    fgets(newOrder.mealName, sizeof(newOrder.mealName), stdin);
    strtok(newOrder.mealName, "\n");

    printf("Enter order date (DD.MM.YYYY): ");
    fgets(newOrder.orderDate, sizeof(newOrder.orderDate), stdin);
    strtok(newOrder.orderDate, "\n");

    printf("Enter status (Loading/Completed/Canceled): ");
    fgets(newOrder.status, sizeof(newOrder.status), stdin);
    strtok(newOrder.status, "\n");

    printf("Enter price: ");
    scanf("%d", &newOrder.price);

    orders[*num_orders] = newOrder;
    (*num_orders)++;

    printf("Order added successfully.\n");
}


void updateOrder(struct Order orders[],int num_orders) 
{
    int id, i;
    printf("\nEnter the order id to update: ");
    scanf("%d", &id);
    getchar();

    for(i=0;i<num_orders;i++) 
	{
        if(orders[i].id==id) 
		{
            int choice;
            while (1) {
                printf("\nOrder found. Which field would you like to update?");
                printf("\n1- Meal name");
                printf("\n2- Table id");
                printf("\n3- Order date");
                printf("\n4- Status");
                printf("\n5- Price");
                printf("\nEnter your choice (1-5): ");

                int result=scanf("%d", &choice);
                getchar();

                if(result!=1 || choice<1 || choice>5) 
				{
                    printf("Invalid choice. Please enter a number between 1 and 5.\n");
                    while (getchar() != '\n');
                    continue;
                }
                break;
            }

            switch (choice) 
			{
                case 1:
                    printf("Enter new meal name: ");
                    fgets(orders[i].mealName, sizeof(orders[i].mealName), stdin);
                    strtok(orders[i].mealName, "\n");
                    break;
                case 2:
                    printf("Enter new table id: ");
                    while (scanf("%d", &orders[i].tableNumber)!=1) {
                    	printf("Invalid input. Please enter a valid number for table id: ");
                    	while (getchar() != '\n');
                    }
                    getchar();
                    break;
                case 3:
                    printf("Enter new order date (DD.MM.YYYY): ");
                    fgets(orders[i].orderDate, sizeof(orders[i].orderDate), stdin);
                    strtok(orders[i].orderDate, "\n");
                    break;
                case 4:
                    printf("Enter new status (Loading/Completed/Canceled): ");
                    fgets(orders[i].status, sizeof(orders[i].status), stdin);
                    strtok(orders[i].status, "\n");
                    break;
                case 5:
                    printf("Enter new price: ");
                    while (scanf("%d", &orders[i].price) != 1) {
                        printf("Invalid input. Please enter a valid number for price: ");
                        while (getchar() != '\n');
                    }
                    getchar();
                    break;
            }

            printf("Order updated successfully.\n");
            return;
        }
    }
    printf("Order with ID %d not found.\n", id);
}


void searchByMeal(struct Order orders[], int num_orders) 
{
    char input[50];
    int found=0;

    printf("\nEnter meal name to search: ");
    getchar();
    fgets(input, sizeof(input), stdin);
    strtok(input, "\n");
	
	int i;
    for(i=0;i<num_orders;i++) 
	{
        char mealCopy[50];
        strcpy(mealCopy, orders[i].mealName);

        if(strcmp(mealCopy, input)==0) 
		{
            if(!found) 
			{
                printf("\nMatching orders for '%s':\n", input);
                printf("ID\tTable\tMeal\t\tDate\t\tStatus\t\tPrice\n");
            }
            printf("%d\t%d\t%-10s\t%-10s\t%-10s\t%d\n",
                orders[i].id,
                orders[i].tableNumber,
                orders[i].mealName,
                orders[i].orderDate,
                orders[i].status,
                orders[i].price);
            found=1;
        }
    }

    if(!found)
        printf("\nNo orders found for the given meal name.\n");
}

void searchByDate(struct Order orders[], int num_orders) 
{
    char input[20];
    int found = 0;

    printf("\nEnter date to search (DD.MM.YYYY): ");
    getchar();
    fgets(input, sizeof(input), stdin);
    strtok(input, "\n");

    int i;
	for(i=0;i<num_orders;i++) 
	{
        if(strcmp(orders[i].orderDate, input)==0) 
		{
            if(!found) 
			{
                printf("\nMatching orders for '%s':\n", input);
                printf("ID\tTable\tMeal\t\tDate\t\tStatus\t\tPrice\n");
            }
            printf("%d\t%d\t%-10s\t%-10s\t%-10s\t%d\n",
                orders[i].id,
                orders[i].tableNumber,
                orders[i].mealName,
                orders[i].orderDate,
                orders[i].status,
                orders[i].price);
            found=1;
        }
    }
    if(!found)
        printf("\nNo orders found for the given date.\n");
}

void listInProgress(struct Order orders[], int num_orders) 
{
    int found=0;

    int i;
	for(i=0;i<num_orders;i++) 
	{
        char status[20];
        strcpy(status, orders[i].status);

        if(strcmp(status, "Loading")==0) 
		{
            if(!found) 
			{
                printf("\nOrders currently in progress:\n");
                printf("ID\tTable\tMeal\t\tDate\t\tStatus\t\tPrice\n");
            }
            printf("%d\t%d\t%-10s\t%-10s\t%-10s\t%d\n",
                orders[i].id,
                orders[i].tableNumber,
                orders[i].mealName,
                orders[i].orderDate,
                orders[i].status,
                orders[i].price);
            found=1;
        }
    }
    if(!found)
        printf("\nNo orders in progress.\n");
}

int calculateRevenueCompleted(struct Order orders[], int index) 
{
    if(index<0)
		return 0;
    if(strcmp(orders[index].status,"Completed")==0) 
        return orders[index].price + calculateRevenueCompleted(orders, index - 1);
    return calculateRevenueCompleted(orders, index-1);
}

int calculateRevenueAll(struct Order orders[], int index) 
{
    if(index<0) 
		return 0;
    return orders[index].price + calculateRevenueAll(orders, index - 1);
}

void totalRevenue(struct Order orders[], int num_orders) 
{
    int completedTotal=calculateRevenueCompleted(orders, num_orders - 1);
    int allTotal=calculateRevenueAll(orders, num_orders - 1);

    printf("\nTotal revenue from completed orders so far: %d TL\n", completedTotal);
    printf("Note: Orders with status \"Loading\" or \"Canceled\" are NOT included in this total.\n");
    printf("If these orders were included, the total revenue would be: %d TL\n", allTotal);
}

void listAllOrders(struct Order orders[], int num_orders) 
{
	printf("\nID\tTable\tMeal\t\tDate\t\tStatus\t\tPrice\n");
    int i;
	for(i=0;i<num_orders;i++) 
	{
        printf("%d\t%d\t%-10s\t%-10s\t%-10s\t%d\n",
            orders[i].id,
            orders[i].tableNumber,
            orders[i].mealName,
            orders[i].orderDate,
            orders[i].status,
            orders[i].price);
	}
}


