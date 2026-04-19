#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct Product {
    int id;
    char name[50];
    int quantity;
    float price;
    struct Product* next;
};

struct Order {
    int productId;
    int orderQty;
    struct Order* next;
};

struct Sale {
    int productId;
    char name[50];
    int soldQty;
    float totalBill;
    struct Sale* next;
};

struct Stack {
    int productId;
    struct Stack* next;
};

struct Product* head = NULL;
struct Order* front = NULL;
struct Order* rear = NULL;
struct Sale* saleHead = NULL;
struct Stack* top = NULL;

float totalRevenue = 0;

void sortById() {
    struct Product *i, *j;
    for (i = head; i && i->next; i = i->next) {
        for (j = i->next; j; j = j->next) {
            if (i->id > j->id) {
                int id = i->id;
                char name[50];
                int qty = i->quantity;
                float price = i->price;

                strcpy(name, i->name);

                i->id = j->id;
                strcpy(i->name, j->name);
                i->quantity = j->quantity;
                i->price = j->price;

                j->id = id;
                strcpy(j->name, name);
                j->quantity = qty;
                j->price = price;
            }
        }
    }
}

void push(int id) {
    struct Stack* newNode = (struct Stack*) malloc(sizeof(struct Stack));
    if (!newNode) return;

    newNode->productId = id;
    newNode->next = top;
    top = newNode;
}

void undoAddProduct() {
    if (!top) {
        printf("Nothing to Undo\n");
        return;
    }

    struct Stack* tempStack = top;
    int id = tempStack->productId;
    top = top->next;
    free(tempStack);

    struct Product *temp = head, *prev = NULL;

    while (temp && temp->id != id) {
        prev = temp;
        temp = temp->next;
    }

    if (!temp) return;

    if (!prev)
        head = temp->next;
    else
        prev->next = temp->next;

    free(temp);
    sortById();

    printf("Last Added Product Removed!\n");
}

int isDuplicate(int id) {
    struct Product* temp = head;
    while (temp) {
        if (temp->id == id)
            return 1;
        temp = temp->next;
    }
    return 0;
}

void addProduct() {
    struct Product* newNode = (struct Product*) malloc(sizeof(struct Product));
    if (!newNode) {
        printf("Memory Error\n");
        return;
    }

    printf("Enter Product ID: ");
    scanf("%d", &newNode->id);

    if (isDuplicate(newNode->id)) {
        printf("Product ID already exists!\n");
        free(newNode);
        return;
    }

    printf("Enter Product Name: ");
    scanf(" %[^\n]", newNode->name);

    printf("Enter Quantity: ");
    scanf("%d", &newNode->quantity);

    printf("Enter Price: ");
    scanf("%f", &newNode->price);

    newNode->next = head;
    head = newNode;

    push(newNode->id);
    sortById();

    printf("Product Added Successfully!\n");
}

void restockProduct() {
    int id, qty;
    printf("Enter Product ID: ");
    scanf("%d", &id);
    printf("Enter Quantity to Add: ");
    scanf("%d", &qty);

    struct Product* temp = head;

    while (temp && temp->id != id)
        temp = temp->next;

    if (!temp) {
        printf("Product Not Found\n");
        return;
    }

    temp->quantity += qty;
    printf("Stock Updated! New Quantity: %d\n", temp->quantity);
}

void searchProduct() {
    int id;
    printf("Enter Product ID: ");
    scanf("%d", &id);

    struct Product* temp = head;

    while (temp) {
        if (temp->id == id) {
            printf("\nID:%d Name:%s Qty:%d Price:%.2f\n",
                   temp->id, temp->name,
                   temp->quantity, temp->price);
            return;
        }
        temp = temp->next;
    }

    printf("Product Not Found\n");
}

void displayProducts() {
    struct Product* temp = head;

    if (!temp) {
        printf("No Products Available\n");
        return;
    }

    while (temp) {
        printf("ID:%d | %s | Qty:%d | Price:%.2f\n",
               temp->id, temp->name,
               temp->quantity, temp->price);
        temp = temp->next;
    }
}

void placeOrder() {
   struct Order* newOrder = (struct Order*) malloc(sizeof(struct Order));
    if (!newOrder) return;

    printf("Enter Product ID: ");
    scanf("%d", &newOrder->productId);

    printf("Enter Quantity: ");
    scanf("%d", &newOrder->orderQty);

    newOrder->next = NULL;

    if (!rear)
        front = rear = newOrder;
    else {
        rear->next = newOrder;
        rear = newOrder;
    }

    printf("Order Placed!\n");
}

void addSaleHistory(int id, char name[], int qty, float bill) {
    struct Sale* newSale = (struct Sale*) malloc(sizeof(struct Sale));
    if (!newSale) return;

    newSale->productId = id;
    strcpy(newSale->name, name);
    newSale->soldQty = qty;
    newSale->totalBill = bill;
    newSale->next = saleHead;
    saleHead = newSale;
}

void processOrder() {
    if (!front) {
        printf("No Orders\n");
        return;
    }

    struct Order* tempOrder = front;
    struct Product* prod = head;

    while (prod && prod->id != tempOrder->productId)
        prod = prod->next;

    if (!prod) {
        printf("Product Not Found\n");
        return;
    }

    if (prod->quantity < tempOrder->orderQty) {
        printf("Insufficient Stock\n");
        return;
    }

    float bill = prod->price * tempOrder->orderQty;

    prod->quantity -= tempOrder->orderQty;
    totalRevenue += bill;

    addSaleHistory(prod->id, prod->name,
                   tempOrder->orderQty, bill);

    printf("Bill: %.2f\n", bill);

    front = front->next;
    if (!front) rear = NULL;

    free(tempOrder);
}

void displaySalesHistory() {
    struct Sale* temp = saleHead;

    if (!temp) {
        printf("No Sales\n");
        return;
    }

    while (temp) {
        printf("ID:%d | %s | Qty:%d | Bill:%.2f\n",
               temp->productId, temp->name,
               temp->soldQty, temp->totalBill);
        temp = temp->next;
    }
}

void showRevenue() {
    printf("Total Revenue: %.2f\n", totalRevenue);
}

int main() {
    int choice;

    while (1) {
        printf("\n1.Add 2.Restock 3.Search 4.Display\n");
        printf("5.Order 6.Process 7.History 8.Revenue\n");
        printf("9.Undo 10.Exit\n");

        scanf("%d", &choice);

        switch (choice) {
            case 1: addProduct(); break;
            case 2: restockProduct(); break;
            case 3: searchProduct(); break;
            case 4: displayProducts(); break;
            case 5: placeOrder(); break;
            case 6: processOrder(); break;
            case 7: displaySalesHistory(); break;
            case 8: showRevenue(); break;
            case 9: undoAddProduct(); break;
            case 10: exit(0);
            default: printf("Invalid\n");
        }
    }
}
