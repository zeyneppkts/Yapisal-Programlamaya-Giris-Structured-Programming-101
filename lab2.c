#include <stdio.h>
#include <stdlib.h>

void free_mat(int**, int);
void print_mat(int);
int cal_size(int, int, int);
int comp_size(int, int, int, int);
void take_pack(int**, int*);


int main(){

    int depo_size, row = 1, flag = 0;
    int* p= &row;
    int* f = &flag;
    int** depo = (int**)calloc(1, sizeof(int*));
    depo[0] = (int*)calloc(4, sizeof(int));

    printf("Deponun boyutunu giriniz: ");
    scanf("%d", &depo_size);

    do{
        take_pack(depo, p, depo_size, f);
        
    }while( flag != 1);

    printf("Günlük sipariş limitiniz dolmuştur!..\n");

    print_mat(depo, p);

    free_mat(depo, p);

    return 0;
}

void take_pack(int** depo, int* p, int depo_size, int* f){
    int** temp;
    int gen, yuk, der, i, j, top = 0;
    printf("Genişlik:\n");
    scanf("%d", &gen);
    printf("Yükseklik:\n");
    scanf("%d", &yuk);
    printf("Derinlik:\n");
    scanf("%d", &der);

    if(comp_size(depo, gen, yuk, der, p) == 0){
        (*p)++;
        temp = (int**)realloc(depo, (*p)  * sizeof(int*));
        if(temp == NULL){
            printf("Bellek ayirma basarisiz!");
            free_mat(depo, p);
            exit(1);
        }
        depo = temp;
        for(i = 0; i < *p; i++){
            temp[i] = (int*)realloc(depo[i], 4 * sizeof(int));

            if(temp[i] == NULL){
                printf("Bellek ayirma basarisiz!");
                return;
            }
            depo[i] = temp[i];
        }
        for(i = *p - 1; i < *p; i++){
                *(*(depo + i)) = gen;
                *(*(depo + i)+ 1) = yuk;
                *(*(depo + i) + 2) = der;
                *(*(depo + i) + 3) = 1;
        }

    }else if(comp_size(depo, gen, yuk, der, p) == 1){
        for(i = 0; i < *p; i++){
            if(*(*(depo + i)) == gen && *(*(depo + i) + 1) == yuk &&*(*(depo + i) + 2) == der){
                *(*(depo + i) + 3)++;
            }
        }

    }

    for(i = 0; i < *p; i++){
        top = top + (cal_size(gen, yuk, der) * *(*(depo + i) + 3));
    }

    if(top >= depo_size){
        *f = 1;
    }
    
}

int cal_size(int gen, int yuk, int der){
    int sonuc = gen*yuk*der;
    return sonuc;
}

void print_mat(int ** depo, int* p){
    int i, j;

    printf("Depoda bulunan paketler:\n");
    for(i = 0; i < *p; i++){
        printf("(%d, %d, %d)- %d\n", depo[i][0], depo[i][1], depo[i][2], depo[i][3]);
    }
}

void free_mat(int ** depo, int* p){
    int i;
    for(i = 0; i < *p; i++){
        free(depo[i]);
    }

    free(depo);
}

int comp_size(int** depo, int gen, int yuk, int der, int* p){
    int i;
    for(i = 0; i < *p; i++){
        if(*(*(depo + i)) == gen && *(*(depo + i) + 1) == yuk &&*(*(depo + i) + 2) == der){
            return 1;
        }
    }
    return 0;
}

