#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct purchase{
    float birim;
    float kilo;
}PURCHASE;

typedef struct product{
    char* name;
    int code;
    struct purchase price;
}PRODUCT;

typedef sturct node{
    PRODUCT* product;
    struct node* next;
}

PRODUCT* initNewProduct(char* name, int code, float birim, float kilo);
void list(NODE* head);
void addProduct(NODE** head, PRODUCT* new_product);
void sumPurchase();
void calcDiscount();

int main(){
    int choice = 0, miktar;
    int exitControl = 1
    char name[100];
    int code;
    float birim, kilo;
    int alis_tipi;
    PRODUCT* new_product;
    NODE* head = NULL;

    new_product = initNewProduct(Domates, 1, 8.25, 23.75);
    addProduct(&head, new_product);
    new_product = initNewProduct(biber, 2, 6.25, 29.50);
    addProduct(&head, new_product);
    new_product = initNewProduct(sut, 3, 15.85, 27.15);
    addProduct(&head, new_product);
    new_product = initNewProduct(peynir, 4, 23.00, 95.50);
    addProduct(&head, new_product);
    new_product = initNewProduct(muz, 5, 13.45, 45.50);
    addProduct(&head, new_product);
    new_product = initNewProduct(armut, 6, 5.50, 20.15);
    addProduct(&head, new_product);

    

    while(exitControl){
        list(head, head->product);
        printf("Urun kodu giriniz:\n");
        scanf("%d", &code);
        printf("Alis tipi giriniz(1: birim 2: kilo):\n");
        scanf("%d", &alis_tipi);
        printf("Miktar giriniz:\n");
        scanf("%d", &miktar);
        
    }


    return 0;
}

PRODUCT* initNewProduct(char* name, int code, float birim, float kilo){
    PRODUCT* new_product = (PRODUCT*)calloc(sizeof(PRODUCT));
    PURCHASE* new_purchase = (PURCHASE*)calloc(sizeof(PURCHASE));

    new_product->code = code;
    new_product->name = (char*)calloc((strlen(name)+1), sizeof(char));
    strcpy(new_product->name, name);
    new_purchase->birim = birim;
    new_purchase->kilo = kilo;

    new_product->price = new_purchase;

    return new_product;
}

void list(NODE* head, PRODUCT* product){
    NODE* current = head;

    while ( current != NULL){
        if( product == NULL){
            printf("Invalid Data");
            return;
        }
        printf("%d\t\t%c\t\t%.2f\t\t%.2f\n", current->product->code, current->product->name, current->product->price.birim, current->product->price.kilo);
        current = current->next;

    }
    
}

void addProduct(NODE** head, PRODUCT* new_product){
    NODE *newNode = (NODE*)calloc(sizeof(NODE));
    newNode->product = new_product;
    newNode->next = NULL;

    if(*head == NULL){
        *head = newNode;
    }else{
        NODE* current = *head;
        while(current->next != NULL){
            current = current->next;
        }
        current->next = newNode;
    }
}
