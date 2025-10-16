#include <stdio.h>
#define MAX 100

/*
ilk satırlarda aynı eleman olmadığını garantilemek için bu fonksiyonu yazdım
*/
int ayni_kontrol(int *matrix, int c){
    int k;
    for(k = 0; k < c; k++){
        if (*(matrix + c) == *(matrix + k)) {
            return 1;
        }
    }
    return 0;
}

int main(){
    int matrix1[2][MAX], matrix2[2][MAX], i, j, k, N, M, toplam, ayni;

    printf("ilk matris icin N degerini girin: ");
    scanf("%d", &N);

    printf("ilk matris elemanlarini girin (ilk satir sayilar, ikinci satir degerler) \n");

    /*Matrislerin değerlerini alırken bir yandan da fonksiyonu da kullanarak aynı sayı olup olmadığını kontrol ettim*/
    for(i = 0; i < 2; i++){
        for(j = 0; j < N; j++){
            if (i == 0){
                do {
                    ayni = 0;
                    scanf("%d", &matrix1[i][j]);
                    ayni = ayni_kontrol(matrix1[i], j);
                    if (ayni) {
                        printf("ilk satirda ayni sayi olamaz. tekrar girin!\n");
                    }
                } while (ayni);
            } else {
                scanf("%d", &matrix1[i][j]);
            }
        }
    }
    
    printf("ikinci matris icin M degerini girin: ");
    scanf("%d", &M);

    printf("ikinci matris elemanlarini girin (ilk satir sayilar, ikinci satir degerler) \n");

    for(i = 0; i < 2; i++){
        for(j = 0; j < M; j++){
            if (i == 0){
                do {
                    ayni = 0;
                    scanf("%d", &matrix2[i][j]);
                    ayni = ayni_kontrol(matrix2[i], j);
                    if (ayni) {
                        printf("ilk satirda ayni sayi olamaz. tekrar girin!\n");
                    }
                } while (ayni);
            } else {
                scanf("%d", &matrix2[i][j]);
            }
        }
    }


    /*
    Matrikslerin ilk satırlarını dolanarak aynı sayı kontrolü yaptım. Aynı sayı varsa toplamasını da yaptırarak yazdırdım.
    */
    printf("Ortak sayilar ve toplamlari: \n");

    i = 0, j = 0;
    while(i < N && j < M){
        if(*(matrix1[0] + i) == *(matrix2[0] + j)){
            toplam = *(*(matrix1 + 1) + i) + *(*(matrix2 + 1) + j);
            printf("%d -> %d + %d = %d", *(matrix1[0] + i), *(*(matrix1 + 1) + i), *(*(matrix2 + 1) + j), toplam);
            i++, j++;
        }else if (*(matrix1[0] + i) < *(matrix2[0] + j)) {
            i++;
        } else {
            j++;
        }

    }

    return 0;
}