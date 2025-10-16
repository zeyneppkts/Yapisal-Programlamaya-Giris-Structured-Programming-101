#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define SERVICE_COUNT 5

typedef struct service {
    char* name;
} SERVICE;

typedef struct member {
    char* name;
    int age;
    SERVICE* services[2];
    int serviceCount;
    struct member* next;
} MEMBER;

const char* serviceNames[SERVICE_COUNT] = {
    "Yuzme",
    "Gym",
    "Tenis",
    "Yoga&Pilates",
    "Beslenme&Diyet"
};

MEMBER* addMember(MEMBER* head, const char* name, int age, int service1, int service2) {
    MEMBER* newMember = (MEMBER*)malloc(sizeof(MEMBER));
    newMember->name = (char*)malloc((strlen(name) + 1) * sizeof(char));
    strcpy(newMember->name, name);
    newMember->age = age;
    newMember->serviceCount = 0;

    if (service1 >= 0 && service1 < SERVICE_COUNT) {
        *(newMember->services + newMember->serviceCount) = (SERVICE*)malloc(sizeof(SERVICE));
        (*(newMember->services + newMember->serviceCount))->name = (char*)malloc((strlen(*(serviceNames + service1)) + 1) * sizeof(char));
        strcpy((*(newMember->services + newMember->serviceCount))->name, *(serviceNames + service1));
        newMember->serviceCount++;
    }
    if (service2 >= 0 && service2 < SERVICE_COUNT) {
        *(newMember->services + newMember->serviceCount) = (SERVICE*)malloc(sizeof(SERVICE));
        (*(newMember->services + newMember->serviceCount))->name = (char*)malloc((strlen(*(serviceNames + service2)) + 1) * sizeof(char));
        strcpy((*(newMember->services + newMember->serviceCount))->name, *(serviceNames + service2));
        newMember->serviceCount++;
    }

    newMember->next = head;
    return newMember;
}

void listMembers(MEMBER* head) {
    MEMBER* current = head;
    int i;
    while (current != NULL) {
        printf("Ad: %s\n", current->name);
        printf("Yas: %d\n", current->age);
        printf("Hizmetler:\n");
        for (i = 0; i < current->serviceCount; i++) {
            printf("%d. %s\n", (i+1) , (*(current->services + i))->name);
        }
        printf("\n");
        current = current->next;
    }
}

void freeMembers(MEMBER* head) {
    MEMBER* current = head;
    int i;
    while (current != NULL) {
        MEMBER* temp = current;
        for (i = 0; i < current->serviceCount; i++) {
            free((*(current->services + i))->name);
            free(*(current->services + i));
        }
        free(current->name);
        current = current->next;
        free(temp);
    }
}

void searchMember(MEMBER* head, const char* name) {
    MEMBER* current = head;
    int i;
    while (current != NULL) {
        if (strcmp(current->name, name) == 0) {
            printf("\nUye Bulundu:\n");
            printf("Ad: %s\n", current->name);
            printf("Yas: %d\n", current->age);
            printf("Hizmetler:\n");
            for (i = 0; i < current->serviceCount; i++) {
                printf("- %s\n", (*(current->services + i))->name);
            }
            return;
        }
        current = current->next;
    }
    printf("\nKullanici bulunamadi.\n");
}

MEMBER* deleteMember(MEMBER* head, const char* name) {
    MEMBER* current = head;
    MEMBER* previous = NULL;
    int i;

    while (current != NULL) {
        if (strcmp(current->name, name) == 0) {
            if (previous == NULL) {
                head = current->next;
            } else {
                previous->next = current->next;
            }

            for (i = 0; i < current->serviceCount; i++) {
                free((*(current->services + i))->name);
                free(*(current->services + i));
            }
            free(current->name);
            free(current);

            printf("\nUye basariyla silindi.\n");
            return head;
        }
        previous = current;
        current = current->next;
    }

    printf("\nKullanici bulunamadi.\n");
    return head;
}

int main() {
    MEMBER* head = NULL;
    int choice;
    int exitControl = 1;
    char name[50];
    int age, service1 = -1, service2 = -1, valid, i;

    while (exitControl) {
        printf("\n1- Yeni Uye Ekle\n");
        printf("2- Uyeleri Listele\n");
        printf("3- Uye Ara\n");
        printf("4- Uye Sil\n");
        printf("5- Cikis\n");
        printf("Seciminizi yapin: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1: {
                service1 = -1;
                service2 = -1;
                valid = 0;

                printf("Uyenin adini girin: ");
                scanf("%s", name);
                printf("Uyenin yasini girin: ");
                scanf("%d", &age);

                printf("Mevcut Hizmetler:\n");
                for (i = 0; i < SERVICE_COUNT; i++) {
                    printf("%d. %s\n", i + 1, *(serviceNames + i));
                }

                while (!valid) {
                    printf("Birinci hizmet secin (1-5): ");
                    scanf("%d", &service1);
                    service1--;
                    valid = (service1 >= 0 && service1 < SERVICE_COUNT);
                    if (!valid) {
                        printf("Gecersiz secim! Lütfen 1-5 arasinda bir deger girin.\n");
                    }
                }

                valid = 0;
                while (!valid) {
                    printf("Ikinci hizmet secin (1-5, yoksa -1): ");
                    scanf("%d", &service2);
                    if (service2 == -1) {
                        service2 = -1;
                        valid = 1;
                    } else {
                        service2--;
                        valid = (service2 >= 0 && service2 < SERVICE_COUNT && service2 != service1);
                        if (!valid) {
                            printf("Gecersiz secim! Ikinci hizmet birinci hizmetten farkli olmali ve 1-5 arasinda bir deger olmali.\n");
                        }
                    }
                }

                head = addMember(head, name, age, service1, service2);
                printf("Uye basariyla eklendi!\n");
                break;
            }
            case 2:
                printf("\nUyeler:\n");
                listMembers(head);
                break;
            case 3: {
                printf("Aramak istediginiz uyenin adini girin: ");
                scanf("%s", name);
                searchMember(head, name);
                break;
            }
            case 4: {
                printf("Silmek istediginiz uyenin adini girin: ");
                scanf("%s", name);
                head = deleteMember(head, name);
                break;
            }
            case 5:
                exitControl = 0;
                freeMembers(head);
                printf("Programdan cikiliyor...\n");
                break;
            default:
                printf("Gecersiz secim! Tekrar deneyin.\n");
        }
    }

    return 0;
}

