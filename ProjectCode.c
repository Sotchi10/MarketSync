#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#define MAX 50
#define MAX_HISTORY 50
#define MAX_NAME 20
typedef struct {
    char name[MAX_NAME];
    int id;
    float price;
    int amount;
    float costPrice;
    float totalcostPrice;
    int sold;
} Item;
typedef struct {
    int itemId;
    char name[MAX_NAME];
    float prices;
    int quantity;
    char boughtBy[MAX_NAME];
    char date[25];
} Purchase;

// Get current date and time as string
void getCurrentDateTime(char *buffer, int size) {
    time_t now = time(NULL);
    struct tm *tm_info = localtime(&now);
    strftime(buffer, size, "%Y-%m-%d %H:%M:%S", tm_info);
}

//Global Variables
int historyCount = 0;
Purchase history[MAX_HISTORY];
int foodCount = 0;
int drinkCount = 0;
int snackCount = 0;
int toolCount = 0;
float accountBalance = 0;
Item *food = NULL;
Item *drink = NULL;
Item *snack = NULL;
Item *tool = NULL;
float totalcostPrice = 0;
float totalsellingPrice = 0;


Item input() {
    Item temp;
    int n;
    printf("Enter information for the Item\n");
    printf("Enter Name: ");
    scanf(" %[^\n]", temp.name);
    printf("Enter ID: ");
    scanf(" %d",  &temp.id);
    printf("Enter Price: ");
    scanf(" %f", &temp.price);
    printf("Enter Amount: ");
    scanf(" %d", &temp.amount);
    temp.sold = 0;
    printf("Enter Cost of Item: ");
    scanf(" %f", &temp.costPrice);
    temp.totalcostPrice = temp.costPrice * temp.amount;
   
    return temp;
}
//FILE OF ITEMS
void savetoFile() {
    FILE *file = fopen("Inventory.txt", "w");
    if (file == NULL) {
        printf("Unable to save file.\n");
        return;
    }
    for (int i = 0; i < foodCount; i++) {
        fprintf(file, "FOOD,%s,%d,%f,%d,%d,%f,%f\n", food[i].name, food[i].id, food[i].price, food[i].amount,food[i].sold,food[i].costPrice, food[i].totalcostPrice );
    }
    for (int i = 0; i < drinkCount; i++) {
        fprintf(file, "Drink,%s,%d,%f,%d,%d,%f,%f\n", drink[i].name, drink[i].id, drink[i].price, drink[i].amount,drink[i].sold,drink[i].costPrice, drink[i].totalcostPrice );
    }
    for (int i = 0; i < snackCount; i++) {
        fprintf(file, "Snack,%s,%d,%f,%d,%d,%f,%f\n", snack[i].name, snack[i].id, snack[i].price, snack[i].amount,snack[i].sold,snack[i].costPrice, snack[i].totalcostPrice );
    }
    for (int i = 0; i < toolCount; i++) {
        fprintf(file, "Tool,%s,%d,%f,%d,%d,%f,%f\n", tool[i].name, tool[i].id, tool[i].price, tool[i].amount,tool[i].sold,tool[i].costPrice, tool[i].totalcostPrice );
    }

    fclose(file);
    printf("Inventory saved.\n");
}
//--------------------------------------------------------------------------------------------------//
//--------------------------------I. SELLER INTERFACE FUNCTION. I-----------------------------------//
//--------------------------------------------------------------------------------------------------//
//1. ADD ITEM
void addItem(int n, int o) {
    switch(o) {
        case 1:
            food = realloc(food,(foodCount + n)*sizeof(Item));
            if(food == NULL) {
                printf("Memory Reallocation Failed\n");
                break;
            }
            if(foodCount >= MAX) {
                printf("The food list is full\n");
                break;
            }
            for(int i = 0; i < n; i++) {
                food[foodCount] = input();
                foodCount++;
            }
            break;
        case 2:
            drink = realloc(drink,(drinkCount + n)*sizeof(Item));
            if(drink == NULL) {
                printf("Memory Reallocation Failed\n");
                break;
            }
            if(drinkCount >= MAX) {
                printf("The drink list is full\n");
                break;
            }
            for(int i = 0; i < n; i++) {
                drink[drinkCount] = input();
                drinkCount++;
            }
            break;
        case 3:
            snack = realloc(snack,(snackCount + n)*sizeof(Item));
            if(snack == NULL) {
                printf("Memory Reallocation Failed\n");
                break;
            }
            if(snackCount >= MAX) {
                printf("The snack list is full\n");
                break;
            }
            for(int i = 0; i < n; i++) {
                snack[snackCount] = input();
                snackCount++;
            }
            break;
        case 4:
            tool = realloc(tool,(toolCount + n)*sizeof(Item));
            if(tool == NULL) {
                printf("Memory Reallocation Failed\n");
                break;
            }
            if(toolCount >= MAX) {
                printf("The tool list is full\n");
                break;
            }
            for(int i = 0; i < n; i++) {
                tool[toolCount] = input();
                toolCount++;
            }
            break;
        default:
            break;
    }
    savetoFile();
}
//3. VIEW INVENTORY
void loadfromFile() {
    FILE *file = fopen("Inventory.txt", "r");
    if (file == NULL) {
        printf("Inventory.txt not found.\n");
        return;
    }

    char category[10];
    Item temp;

    while (fscanf(file, "%[^,],%[^,],%d,%f,%d,%d,%f,%f\n", category, temp.name, &temp.id, &temp.price, &temp.amount, &temp.sold, &temp.costPrice, &temp.totalcostPrice ) == 8) {
        if (strcmp(category, "FOOD") == 0) {
            food = realloc(food, (foodCount + 1) * sizeof(Item));
            food[foodCount] = temp;
            foodCount++;
        } else if (strcmp(category, "Drink") == 0) {
            drink = realloc(drink, (drinkCount + 1) * sizeof(Item));
            drink[drinkCount] = temp;
            drinkCount++;
        } else if (strcmp(category, "Snack") == 0) {
            snack = realloc(snack, (snackCount + 1) * sizeof(Item));
            snack[snackCount] = temp;
            snackCount++;
        } else if (strcmp(category, "Tool") == 0) {
            tool = realloc(tool, (toolCount + 1) * sizeof(Item));
            tool[toolCount] = temp;
            toolCount++;
        }
    }

    fclose(file);
    printf("Inventory loaded.\n");
} 
void printOutput (Item item) {
    printf("O-------------------------------------O\n");
    printf("Name: %s\n", item.name);
    printf("ID: %d\n", item.id);
    printf("Price: %.2f$\n", item.price);
    printf("Amount: %d\n", item.amount);
    printf("O-------------------------------------O\n\n");
}
void viewInventory (int o) {
    printf("\n+----------------------------------------+\n");
    printf("|               Inventory                |\n");
    printf("+----------------------------------------+\n");
    switch(o) {
        case 1:
            if(foodCount == 0) {
                printf("There is no products inside Food Category.\n");
                return;
            } else {
            printf("        FOODS\n");
            for(int i = 0; i < foodCount; i++) {
               printOutput(food[i]);
            }
            printf("-------------------END--------------------\n\n\n\n");
            }
            return;
        case 2:
            if(drinkCount == 0) {
                printf("There is no products inside Drink Category.\n");
            } else {
            printf("        DRINKS\n");
            for(int i = 0; i < drinkCount; i++) {
               printOutput(drink[i]);
            }
            printf("-------------------END--------------------\n\n\n\n");
        }
            return;
        case 3:
            if(snackCount == 0) {
                printf("There is no products inside Snack Category.\n");
            } else {
            printf("        SNACKS\n");
            for(int i = 0; i < snackCount; i++) {
                printOutput(snack[i]);
            }
                 printf("-------------------END--------------------\n\n\n\n");
            }
            return;
        case 4:
            if(toolCount == 0) {
                printf("There is no products inside Tool Category.\n");
            } else {
                printf("        TOOLS\n");
                for(int i = 0; i < toolCount; i++) {
                    printOutput(tool[i]);
                }
                printf("-------------------END--------------------\n\n\n\n"); 
            }
            return;
        case 5: //Show all Inventory
            if(foodCount == 0 && drinkCount == 0 && snackCount == 0 && toolCount == 0) {
                printf("No products are Found inside the inventory.\n");
                return;
            } else {
                 printf("        FOODS\n");
            for(int i = 0; i < foodCount; i++) {
                printOutput(food[i]);
            }
                     printf("-------------------END--------------------\n\n\n\n");
            printf("        DRINKS\n");
            for(int i = 0; i < drinkCount; i++) {
               printOutput(drink[i]);
            }
                      printf("-------------------END--------------------\n\n\n\n");
            printf("        SNACKS\n");
            for(int i = 0; i < snackCount; i++) {
                printOutput(snack[i]);
            }
                    printf("-------------------END--------------------\n\n\n\n");
            printf("        TOOLS\n");
            for(int i = 0; i < toolCount; i++) {
                printOutput(tool[i]);
            }
            printf("-------------------END--------------------\n\n\n\n");
            }
         
            return;
        default:
            return;
    }
}
//4. View Profit
void viewProfit () {
    float totalcostPrice;
    float totalsellingPrice;
    for(int i = 0; i < foodCount; i++) {
        totalsellingPrice += food[i].sold*food[i].price;
        totalcostPrice += food[i].totalcostPrice;
    }
    for(int i = 0; i < drinkCount; i++) {
        totalsellingPrice += drink[i].sold*drink[i].price;
        totalcostPrice += drink[i].totalcostPrice;
    }
    for(int i = 0; i < snackCount; i++) {
        totalsellingPrice += snack[i].sold*snack[i].price;
        totalcostPrice += snack[i].totalcostPrice;
    }
    for(int i = 0; i < toolCount; i++) {
        totalsellingPrice += tool[i].sold*tool[i].price;
        totalcostPrice += tool[i].totalcostPrice;
    }
    printf("totalcostPrice: %.2f$\n", totalcostPrice);
    printf("totalsellingPrice: %.2f$\n", totalsellingPrice);
    int Profit = totalsellingPrice - totalcostPrice;
    printf("Profit: %d$\n", Profit);
    float profitPercent = ((float)Profit/totalcostPrice)*100;
    printf("\n╔════════════════════════════════════════════╗\n");
    printf("║            💰 MARKET PROFIT REPORT         ║\n");
    printf("╚════════════════════════════════════════════╝\n");

    printf("Total Cost Price     : %.2f$\n", totalcostPrice);
    printf("Total Selling Revenue: %.2f$\n", totalsellingPrice);
    
    if (Profit >= 0) {
        printf("Total Profit         : %.2f$\n", Profit);
        printf("Profit Percentage    : %.2f%%\n", profitPercent);
        printf("STATUS               : PROFIT\n");
    } else {
        printf("Total Loss           : %.2f$\n", -Profit);
        printf("Loss Percentage      : %.2f%%\n", -profitPercent);
        printf("STATUS               : LOSS\n");
    }

    printf("══════════════════════════════════════════════\n");
}
//2. Update Stocks
void updateStock (int O) {
    int ID;
    int q,price;
    float totalcostPrice;
    float totalsellingPrice;
    viewInventory(O);
    printf("What do you want to update?\nEnter ID: ");
    scanf(" %d", &ID);
    switch(O) {
        case 1:
            for(int i = 0; i < foodCount; i++) {
               printOutput(food[i]);
            }
            for(int i = 0; i < foodCount; i++) {
                if(ID == food[i].id) {
                    printf(">Updating on %s<\n", food[i].name);
                    printf("Item cost price: %.2f\n", food[i].costPrice);
                    printf("Increase quantity: ");
                    scanf(" %d", &q);
                    food[i].amount += q;
                    printf("Update price to: ");
                    scanf(" %d", &price);
                    food[i].price = price;
                    totalcostPrice += (q * food[i].costPrice);
                    printOutput(food[i]);
                   
                }
            }
            break;
        case 2:
            for(int i = 0; i < drinkCount; i++) {
               printOutput(drink[i]);
            }
            for(int i = 0; i < drinkCount; i++) {
                if(ID == drink[i].id) {
                    printf(">Updating on %s<\n", drink[i].name);
                     printf("Item cost price: %.2f\n", drink[i].costPrice);
                    printf("Update amount: ");
                    scanf(" %d", &q);
                    drink[i].amount += q;
                    printf("Update price to: ");
                    scanf(" %d", &price);
                    drink[i].price = price;
                   totalcostPrice += q*drink[i].costPrice;
                    printOutput(drink[i]);
                }
              
            }
            break;
        case 3:
            for(int i = 0; i < snackCount; i++) {
                 printOutput(snack[i]);
            }
            for(int i = 0; i < snackCount; i++) {
                if(ID == snack[i].id) {
                    printf(">Updating on %s<\n", snack[i].name);
                     printf("Item cost price: %.2f\n", snack[i].costPrice);
                    printf("Update amount: ");
                    scanf(" %d", &q);
                    snack[i].amount += q;
                    printf("Update price to: ");
                    scanf(" %d", &price);
                    snack[i].price = price;
                    totalcostPrice += q*snack[i].costPrice;
                    printOutput(snack[i]);
                
                }
            }
            break;
        case 4:
            for(int i = 0; i < toolCount; i++) {
                printOutput(tool[i]);
            }
            for(int i = 0; i < toolCount; i++) {
                if(ID == tool[i].id) {
                    printf(">Updating on %s<\n", tool[i].name);
                     printf("Item cost price: %.2f\n", tool[i].costPrice);
                    printf("Update amount: ");
                    scanf(" %d", &q);
                    tool[i].amount += q;
                    printf("Update price to: ");
                    scanf(" %d", &price);
                    tool[i].price = price;
                    totalcostPrice += q*tool[i].costPrice;
                    printOutput(tool[i]);
             
                }
            }
            break;
        default : 
            break;
    }
    savetoFile();
}
//8. Remove Items
void removeItem(int O) {
    int ID;
    printf("Enter item ID to remove: ");
    scanf(" %d", &ID);
    
    Item *arr = NULL;
    int *count = NULL;
    //Get item counts of each category
    switch (O) {
        case 1: 
            arr = food; 
            count = &foodCount;
            break;
        case 2:
            arr = drink; 
            count = &drinkCount; 
            break;
        case 3:
            arr = snack; 
            count = &snackCount; 
            break;
        case 4: 
            arr = tool; 
            count = &toolCount; 
            break;
        default: 
            break;
    }
    int found = 0;
    for (int i = 0; i < *count && found != 1; i++) {
        if (arr[i].id == ID) {
            found = 1;
            for (int j = i; j < (*count - 1); j++) {
                arr[j] = arr[j + 1];
            }
            (*count)--;
            arr = realloc(arr, (*count) * sizeof(Item));
            printf("Item '%s' removed.\n", arr[i].name);
            break;
        }
    }

    if (!found) {
        printf("Item not found.\n");
    }

    switch (O) {
        case 1: 
            food = arr; 
            break;
        case 2: 
            drink = arr; 
            break;
        case 3: 
            snack = arr; 
            break;
        case 4: 
            tool = arr; 
            break;
    }
    savetoFile(); 
}
void selectCate() {
    printf("+----------------------------------------+\n");
    printf("|             Select category            |\n");
    printf("|  1. Foods                              |\n");
    printf("|  2. Drinks                             |\n");
    printf("|  3. Snacks                             |\n");
    printf("|  4. Tools                              |\n");
    printf("|  5. View All Items                     |\n");
    printf("+----------------------------------------+\n");
}
//5. View Most Viral Product
void mostsoldItem() {
    int mostSold = 0;
    char mostSoldName[20];
    int mostSoldID = 0;
    char category[MAX_NAME];
    // Check foods
    for (int i = 0; i < foodCount; i++) {
        if (food[i].sold > mostSold) {
            mostSold = food[i].sold;
            strcpy(mostSoldName, food[i].name);
            mostSoldID = food[i].id;
            strcpy(category,"FOODS");
        }
    }

    // Check drinks
    for (int i = 0; i < drinkCount; i++) {
        if (drink[i].sold > mostSold) {
            mostSold = drink[i].sold;
            strcpy(mostSoldName, drink[i].name);
            mostSoldID = drink[i].id;
            strcpy(category,"DRINKS");
        }
    }

    // Check snacks
    for (int i = 0; i < snackCount; i++) {
        if (snack[i].sold > mostSold) {
            mostSold = snack[i].sold;
            strcpy(mostSoldName, snack[i].name);
            mostSoldID = snack[i].id;
            strcpy(category,"SNACKS");
        }
    }

    // Check tools
    for (int i = 0; i < toolCount; i++) {
        if (tool[i].sold > mostSold) {
            mostSold = tool[i].sold;
            strcpy(mostSoldName, tool[i].name);
            mostSoldID = tool[i].id;
            strcpy(category, "TOOLS");
        }
    }

    printf("\n╔════════════════════════════════════╗\n");
    printf("║        🔥 MOST SOLD PRODUCT        ║\n");
    printf("╚════════════════════════════════════╝\n");

    if (mostSold > 0) {
        printf("Name     : %s\n", mostSoldName);
        printf("ID       : %d\n", mostSoldID);
        printf("Category : %s\n", category);
        printf("Sold     : %d times\n", mostSold);
        printf("This is your best-performing product!\n");
    } else {
        printf("No products have been sold yet.\n");
    }

    printf("══════════════════════════════════════\n");
}
//7. Set Discount
int setDiscount (int O) {
    int ID,discount;
    float afterDis;
    viewInventory(O);
    printf("Enter product ID: ");
    scanf(" %d", &ID);
    switch(O) {
        case 1: 
            
            for(int i = 0; i < foodCount; i++) {
                if(ID == food[i].id) {
                    printf("Percentage of Discount: ");
                    scanf(" %d", &discount);
                    if (discount < 0 || discount > 100) {
                        printf("Invalid discount percentage.\n");
                        break;
                    }
                    afterDis = (100.00-discount)/100 * food[i].price;
                    food[i].price = afterDis;
                    printf("Price after %d percent discount: %.2f$\n", discount, afterDis);
                    break;
                }
            }
            break;
        case 2:
           
            for(int i = 0; i < drinkCount; i++) {
                if(ID == drink[i].id) {
                    printf("Percentage of Discount: ");
                    scanf(" %d", &discount);
                    if (discount < 0 || discount > 100) {
                        printf("Invalid discount percentage.\n");
                        break;
                    }
                    afterDis = (100.00-discount)/100 * drink[i].price;
                    drink[i].price = afterDis;
                    printf("Price after %d percent discount: %.2f$\n", discount, afterDis);
                    break;
                }
            }
            break;
        case 3:
           
            for(int i = 0; i < snackCount; i++) {
                if(ID == snack[i].id) {
                    printf("Percentage of Discount: ");
                    scanf(" %d", &discount);
                    if (discount < 0 || discount > 100) {
                        printf("Invalid discount percentage.\n");
                        break;
                    }
                    afterDis = (100.00-discount)/100 * snack[i].price;
                    snack[i].price = afterDis;
                    printf("Price after %d percent discount: %.2f$\n", discount, afterDis);
                    break;
                }
            }
            break;
        case 4:
           
            for(int i = 0; i < toolCount; i++) {
                if(ID == tool[i].id) {
                    printf("Percentage of Discount: ");
                    scanf(" %d", &discount);
                    if (discount < 0 || discount > 100) {
                        printf("Invalid discount percentage.\n");
                        break;
                    }
                    afterDis = (100.00-discount)/100 * tool[i].price;
                    printf("Price after %d percent discount: %.2f$\n", discount, afterDis);
                    break;
                }
            }
            break;
        default:
            printf("Invalid Option!\n");
            break;
    }
    savetoFile();
}

//-------------------------II. PURCHASED HISTORY . II------------------------------//
void savePurchaseToFile(Purchase p) {
    FILE *fp = fopen("history.txt", "a"); // append mode
    if (fp == NULL) {
        printf("Error saving history!\n");
        return;
    }
    fprintf(fp, "%d,%s,%.2f,%d,%s,%s\n",
            p.itemId, p.name, p.prices, p.quantity, p.boughtBy, p.date);
    fclose(fp);
}
void loadHistoryFromFile() {
    FILE *fp = fopen("history.txt", "r");
    if (fp == NULL) { 
        return; // File doesn't exist yet
    }
    while (fscanf(fp, "%d,%[^,],%f,%d,%[^,],%[^\n]\n",
                  &history[historyCount].itemId,
                  history[historyCount].name,
                  &history[historyCount].prices,
                  &history[historyCount].quantity,
                  history[historyCount].boughtBy,
                  history[historyCount].date) == 6) {
        historyCount++;
        if (historyCount >= MAX_HISTORY) {
            break;
        }
    }
    fclose(fp); 
}
void viewHistory() {
   
    if (historyCount == 0) {
        printf("No purchases yet.\n");
        return;
    }
    printf("\n+----------------------------------------+\n");
    printf("|                 HISTORY                |\n");
    printf("+----------------------------------------+\n");
    for (int i = 0; i < historyCount; i++) {
        printf("\nBuyer%dInformation\n", i+1);
        printf("O-------------------------O\n");
        printf("Name: %s", history[i].boughtBy);
        printf("Product: %s x %d\n", history[i].name, history[i].quantity);
        printf("Total: %.2f$\n", history[i].quantity*history[i].prices);
        printf("Date: %s\n", history[i].date);
        printf("O-------------------------O\n");
    }
}
//-------------------------III. SELLER INTERFACE .III-----------------------------//
//Seller Menu
void sellerMenu () {
    printf("\n+----------------------------------------+\n");
    printf("|             SELLER MENU                |\n");
    printf("+----------------------------------------+\n");
    printf("| 1. Add Item                            |\n");
    printf("| 2. Update Stocks                       |\n");
    printf("| 3. View Inventory                      |\n");
    printf("| 4. View Profits                        |\n");
    printf("| 5. View Most Sold Product              |\n");
    printf("| 6. Track Buyer History                 |\n");
    printf("| 7. Set Discount                        |\n");
    printf("| 8. Remove Item                         |\n");
    printf("| 9. Back                                |\n");
    printf("+----------------------------------------+\n");
}
void sellerInterface () {
    int option,discount,afterDis;
    int n,o;
    do {
    sellerMenu();
    printf("Enter your choice: ");
    scanf(" %d", &option);
    switch(option) {
        case 1: 
            printf("--Adding Items--\n");
            printf("How many items you want to add?\n");
            scanf(" %d", &n);
            selectCate();
            scanf(" %d", &o);
            addItem(n,o);
            break;
        case 2: 
            printf("\n\n               Updating Stocks         \n");
            selectCate();
            scanf(" %d", &o);
            updateStock(o);
            break;
        case 3: 
            selectCate();
            printf("Enter your choice: ");
            scanf(" %d", &o);
            viewInventory(o);
            break;
        case 4: 
            viewProfit();
            break;
        case 5: 
            mostsoldItem();
            break;
        case 6: 
            viewHistory();
            break;
        case 7: 
            selectCate();
            printf("Enter choice: ");
            scanf(" %d", &o);
            setDiscount(o);
            break;
        case 8: 
        printf("\n+----------------------------------------+\n");
        printf("|      Removing Item from category       |\n");
        printf("+----------------------------------------+\n");
            selectCate();
            scanf(" %d", &o);
            viewInventory(o);
            removeItem(o);
            break;
        case 9:
            printf("..................Exiting Seller Interface...............\n\n\n\n");
            break;;
        default: 
            printf("Invalid Choice!/n");
            break;
    }
    } while(option != 9);
    return;
}

//--------------------------------------------------------------------------------------------------//
//-------------------------------IV. BUYER INTERFACE FUNCTION .IV-----------------------------------//
//--------------------------------------------------------------------------------------------------//
//1. Search Item
void searchItems() {
    char keyword[MAX_NAME];
    int found = 0;
    printf("Enter item name to search: ");
    scanf(" %[^\n]", keyword);

    // Search Foods
    for (int i = 0; i < foodCount; i++) {
        if (strcmp(food[i].name, keyword) == 0) {
            printf("Product is in Food Category: %s (ID: %d)\n", food[i].name, food[i].id);
            found = 1;
        }
    }

    // Search Drinks
    for (int i = 0; i < drinkCount; i++) {
        if (strcmp(drink[i].name, keyword) == 0) {
            printf("Product is in Drink Category: %s (ID: %d)\n", drink[i].name, drink[i].id);
            found = 1;
        }
    }

    // Search Snacks
    for (int i = 0; i < snackCount; i++) {
        if (strcmp(snack[i].name, keyword) == 0) {
            printf("Product is in Snack Category: %s (ID: %d)\n", snack[i].name, snack[i].id);
            found = 1;
        }
    }

    // Search Tools
    for (int i = 0; i < toolCount; i++) {
        if (strcmp(tool[i].name, keyword) == 0) {
            printf("Product is in Tool Category: %s (ID: %d)\n", tool[i].name, tool[i].id);
            found = 1;
        }
    }

    if (!found) {
        printf("No items found with name: %s\n", keyword);
    }
}
//2. Search by ID
void searchItemsID() {
    int id;
    int found = 0;
    printf("Enter item ID to search: ");
    scanf(" %d", &id);

    for (int i = 0; i < foodCount; i++) {
        if (food[i].id == id) {
            printf("Found in Food Category: %s\n", food[i].name);
            found = 1;
        }
    }

    for (int i = 0; i < drinkCount; i++) {
        if (drink[i].id == id) {
            printf("Found in Drink Category: %s\n", drink[i].name);
            found = 1;
        }
    }

    for (int i = 0; i < snackCount; i++) {
        if (snack[i].id == id) {
            printf("Found in Snack Category: %s\n", snack[i].name);
            found = 1;
        }
    }

    for (int i = 0; i < toolCount; i++) {
        if (tool[i].id == id) {
            printf("Found in Tool Category: %s\n", tool[i].name);
            found = 1;
        }
    }

    if (!found) {
        printf("No items found with ID: %d\n", id);
    }
}

//3. BuyItem
void buyFromCategory(int o) {
    int id, qty;
    char buyer[30];
    Item *category = NULL;
    int *count = NULL;
    accountBalance = ((rand() % 15001) + 5000) / 100.0; //$50.00 to $200.00
  
    // Assign array and count pointer based on category
    switch (o) {
        case 1: 
            category = food; 
            count = &foodCount; 
            break;
        case 2: 
            category = drink; 
            count = &drinkCount; 
            break;
        case 3: 
            category = snack; 
            count = &snackCount; 
            break;
        case 4: 
            category = tool; 
            count = &toolCount; 
            break;
        default:
            printf("Invalid category.\n");
            return;
    }
   
    // Display current items
    viewInventory(o);
    printf("Enter your name: ");
    getchar(); // Clear newline
    fgets(buyer, sizeof(buyer), stdin);
    printf("|Your Balance: %.2f|\n", accountBalance);
    printf("Enter item ID: ");
    scanf("%d", &id);

    int found = 0;
    for (int i = 0; i < *count; i++) {
        if (category[i].id == id) {
            found = 1;
            printf("Item found: %s | Price: %.2f$ | Available: %d\n",
                   category[i].name, category[i].price, category[i].amount);

            printf("Enter quantity to buy: ");
            scanf("%d", &qty);

        
            float total = qty * category[i].price;
            if (accountBalance < total) {
                printf("Not enough balance. Your balance is %.2f$\n", accountBalance);
                return;
            }
            // Perform purchase
            if (qty > category[i].amount) {
                printf("Invalid quantity.\n");
                return;
            } else {
                category[i].amount -= qty;
                category[i].sold += qty;
                accountBalance -= total;
            }
            // Save to purchase history
            Purchase p;
            strcpy(p.name, category[i].name);
            p.itemId = category[i].id;
            p.prices = category[i].price;
            p.quantity = qty;
            strcpy(p.boughtBy, buyer);
            getCurrentDateTime(p.date, sizeof(p.date));
            savePurchaseToFile(p);

            if (historyCount < MAX_HISTORY) {
                history[historyCount++] = p;
            }
            if (qty > category[i].amount) {
                printf("Your Purchase failed!\n");
                return;
            } else  if (qty < category[i].amount) {
                printf("\nPurchase successful!\n");
                printf("Bought %d x %s for %.2f$\n", qty, category[i].name, total);
                printf("Remaining balance: %.2f$\n", accountBalance);
                savetoFile(); // Save updated inventory
            }
            return;
        }
    }

    if (!found) {
        printf("Item not found with ID: %d\n", id);
    }
}
//------------------------V. BUYER INTERFACE .V---------------------------------//
//Buyer menu
void buyerMenu() {
    printf("\n+----------------------------------------+\n");
    printf("|              BUYER MENU                |\n");
    printf("+----------------------------------------+\n");
    printf("| 1. Search Items by Name                |\n");
    printf("| 2. Search Items by ID                  |\n");
    printf("| 3. Buy Items                           |\n");
    printf("| 4. View Trending Products              |\n");
    printf("| 5. View Purchase History               |\n");
    printf("| 6. Back                                |\n");
    printf("+----------------------------------------+\n");

}
void buyerInterface () {
    int option,o;

    do {
    buyerMenu();
    printf("Enter your choice: ");
    scanf(" %d", &option);
    switch(option) {
        case 1: 
            printf("\n===== Searching for Products by name =====\n");
            searchItems();
            printf("==========================================\n\n\n");
            break;
        case 2: 
            printf("\n===== Searching for Products by ID =====\n");
            searchItemsID();
            printf("==========================================\n\n\n");
            break;
        case 3: 
            printf("\n===== Buying Item =====\n");
            selectCate();
            int o;
            printf("Enter your choice: ");
            scanf(" %d", &o);
            buyFromCategory(o);
            printf("==========================================\n\n\n");
            break;
        case 4:  
            mostsoldItem();
            break;
        case 5:
            printf("\n===== Viewing History of Buyers =====\n");
            viewHistory();
            printf("==========================================\n\n\n");
            break;
        default:
        
            printf("..................Exiting Buyer Interface.................\n");
            return;
    }
    }while(option != 8);
}
//--------------------------------------------------------------------------------------------------//
//-------------------------------------------MAIN---------------------------------------------------//
//--------------------------------------------------------------------------------------------------//
//Main Menu
void mainMenu() {
    printf("\n====================================================\n");
    printf("             🛒 Welcome to MarketSync 🛍️            \n");
    printf("====================================================\n");
    printf("Select your role to begin:\n\n");
    printf(" [1] Seller - Manage inventory, profits & more\n");
    printf(" [2] Buyer  - Search & buy products with ease\n");
    printf(" [3] Exit   - Leave the system\n");
    printf("\n====================================================\n");
}
int main () {
    srand(time(NULL));
    loadfromFile();
    loadHistoryFromFile();
    system("chcp 65001"); // Enables UTF-8 encoding for emojis
    int option;
    do {
        mainMenu();
        printf("Enter your choice: ");
        scanf(" %d", &option);
        switch(option) {
        case 1: 
            sellerInterface();
            break;
        case 2: 
            buyerInterface();
            break;
            case 3:
                printf("Exiting..");
                return 0;
        default: 
            printf("Invalid option\n");
            return 0;
        }
    } while (option != 3);
    free(food);
    free(drink);
    free(snack);
    free(tool);
    return 0;
}