#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct Kargo {
    char name[30];
    char sehir[20];
    char takipKodu[20];
    char gun[15];
    char durum[15];
    struct Kargo* next;
} KARGO;

void addList(KARGO **head, KARGO *newNode);
void readFile(KARGO **head, char *dosyaAdi);
void printList(KARGO *head);
void personalFile(KARGO *head);
void waitingList(KARGO *head);
void rapor(KARGO *head);

int main(){
    KARGO *head = NULL;

    readFile(&head, "kargolar.txt");
    printf("Kargo Bilgileri:\n");
    printList(head);
    personalFile(head);
    waitingList(head);
    rapor(head);

    return 0;
}

void addList(KARGO **head, KARGO *newNode) {
    KARGO *temp = *head;

    if (*head == NULL || strcmp(newNode->takipKodu, (*head)->takipKodu) < 0) {
        newNode->next = *head;
        *head = newNode;
        return;
    }

    while (temp->next != NULL && strcmp(newNode->takipKodu, temp->next->takipKodu) > 0){
        temp = temp->next;
    }
    newNode->next = temp->next;
    temp->next = newNode;
}

void readFile(KARGO **head, char *dosyaAdi) {
    FILE *f;
    KARGO *newNode;
    f = fopen(dosyaAdi, "r");

    if (f == NULL) {
        return;
    }

    while ((newNode = (KARGO*)malloc(sizeof(KARGO))) != NULL && fscanf(f, "%s %s %s %s %s", newNode->takipKodu, newNode->name, newNode->sehir, newNode->gun, newNode->durum) == 5) {
        newNode->next = NULL;
        addList(head, newNode);
    }

    if (newNode != NULL) {
        free(newNode);
    }
    fclose(f);
}

void printList(KARGO *head) {
    KARGO* curr = head;
    while (curr != NULL) {
        printf("%s, %s, %s, %s, %s\n", curr->takipKodu, curr->name, curr->sehir, curr->gun, curr->durum);
        curr = curr->next;
    }
}

void personalFile(KARGO *head) {
    FILE *f;
    char dosyaAdi[40];
    KARGO* curr = head;

    while (curr != NULL) {
        sprintf(dosyaAdi, "%s.txt", curr->name);
        f = fopen(dosyaAdi, "a");
        if(f != NULL){
            fprintf(f, "%s adli göndericiye ait %s no'lu kargo, %s günü %s şehrine gönderildi.\nDurum: %s.\n\n", curr->name, curr->takipKodu, curr->gun, curr->sehir, curr->durum);
            fclose(f);
        }
        curr = curr->next;
    }
}

void waitingList(KARGO *head) {
    FILE *f;
    KARGO* curr = head;
    f = fopen("bekleyenler.txt", "w");
    while (curr != NULL) {
        if (strcmp(curr->durum, "Beklemede") == 0){
            fprintf(f, "%s %s %s %s %s\n", curr->takipKodu, curr->name, curr->sehir, curr->gun, curr->durum);
        }
        curr = curr->next;
    }
    fclose(f);
}

void rapor(KARGO *head) {
    char **sehirler = NULL;
    int *delivered = NULL;
    int *waiting = NULL;
    int n = 0, i, flag;
    FILE *f;
    KARGO *curr = head;

    while (curr) {
        flag = 0;
        i = 0;
        while (i < n && !flag) {
            if (strcmp(sehirler[i], curr->sehir) == 0) {
                flag = 1;
            } else {
                i++;
            }
        }
        if (!flag) {
            sehirler = (char**)realloc(sehirler, (n + 1) * sizeof(char*));
            delivered = (int*)realloc(delivered, (n + 1) * sizeof(int));
            waiting = (int*)realloc(waiting, (n + 1) * sizeof(int));
            sehirler[n] = (char*)malloc(20 * sizeof(char));
            strcpy(sehirler[n], curr->sehir);
            delivered[n] = 0;
            waiting[n] = 0;
            i = n;
            n++;
        }
        if (strcmp(curr->durum, "Teslim Edildi") == 0)
            delivered[i]++;
        else
            waiting[i]++;
        curr = curr->next;
    }
    f = fopen("rapor.txt", "w");
    if (f == NULL) {
        for (i = 0; i < n; i++){
            free(sehirler[i]);
        }
        free(sehirler); 
        free(delivered); 
        free(waiting);
        return;
    }
    for (i = 0; i < n; i++){
        fprintf(f, "%s -> Teslim Edildi: %d, Beklemede: %d\n", sehirler[i], delivered[i], waiting[i]);
    }
    fclose(f);

    for (i = 0; i < n; i++){
        free(sehirler[i]);
    }
    free(sehirler); 
    free(delivered); 
    free(waiting);

}