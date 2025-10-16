#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

typedef struct Base{
    int id;
    char name[50];
    char surname[50];
}BASE;

typedef struct Writer{
    BASE base;
    struct Writer* next;
}WRITER;

typedef struct Student{
    BASE base;
    int point;
    struct Student* next;
    struct Student* prev;
}STUDENT;

typedef struct BookCopy{
    char label[30];
    int borrowerID;
    struct BookCopy* next;
}BOOKCOPY;

typedef struct Book{
    char name[100];
    char isbn[20];
    int copyCount;
    BOOKCOPY* copies;
    struct Book* next;
}BOOK;

typedef struct BookWriter{
    char isbn[20];
    int writerID;
    struct BookWriter* next;
}BOOKWRITER;

typedef struct BorrowRecord{
    char bookLabel[30];
    int studentID;
    int status;
    char date[11];
    struct BorrowRecord* next;
}BORROWRECORD;

typedef void* (*AddFunc)(void*);
typedef void* (*DeleteFunc)(void*);
typedef void  (*UpdateFunc)(void*);
typedef void  (*ListFunc)(void*);

int menu(WRITER**, STUDENT**, BOOK**, BOOKWRITER**, BORROWRECORD**);

void getCurrentDate(char*);
int parseDateComponent(const char*, int);
int calculateDateDifferenceInDays(const char*, const char*);

void* addWriter(void*);
int getNextWriterID(WRITER*);
void* deleteWriter(void*, BOOKWRITER**);
void updateWriter(void*);
void listWriters(void*);
void showWriterInfo(WRITER*, BOOKWRITER*, BOOK*);
void saveWritersCSV(WRITER*, const char*);

void* addStudent(void*);
void* deleteStudent(void*);
void updateStudent(void*);
void listStudents(void*);
STUDENT* findStudent(STUDENT*, int);
void listStudentsWithUnreturnedBooks(STUDENT*, BORROWRECORD*);
void listPenalizedStudents(STUDENT*);
void showStudentInfo(STUDENT*, BORROWRECORD*);
void saveStudentsCSV(STUDENT*, const char*);

void* addBook(void*);
void* deleteBook(void*);
void updateBook(void*);
void listBooks(void*);
BOOK* findBookByISBN(BOOK*, const char*);
BOOKCOPY* findBookCopyByLabel(BOOK*, const char*);
void listBooksOnShelf(BOOK*);
void listOverdueBooks(BORROWRECORD*);
void showBookInfo(BOOK*);
void saveBooksCSV(BOOK*, const char*);
void saveBookCopiesCSV(BOOK*, const char*);

BOOKWRITER* addBookWriter(BOOKWRITER*);
void updateBookWriter(void*);
void updateBookWriterOnWriterDelete(BOOKWRITER**, int);
void listBookWriters(BOOKWRITER*);
void saveBookWriterCSV(BOOKWRITER*, const char*);


BORROWRECORD* addBorrowRecordToList(BORROWRECORD*, const char*, int, int, const char*);
void borrowBook(STUDENT*, BOOK* , BORROWRECORD**);
void returnBook(STUDENT*, BOOK*, BORROWRECORD**);
void listBorrowRecords(BORROWRECORD*);
void saveBorrowRecordsCSV(BORROWRECORD*, const char*);



int main(){
    WRITER* writerHead = NULL;
    STUDENT* studentHead = NULL;
    BOOK* bookHead = NULL;
    BOOKWRITER* bookWriterHead = NULL;
    BORROWRECORD* borrowRecordHead = NULL;

    int check = 1;

    do{
        check = menu(&writerHead, &studentHead, &bookHead, &bookWriterHead, &borrowRecordHead);
    }while(check != 0);

    while (writerHead) {
        WRITER* temp = writerHead;
        writerHead = writerHead->next;
        free(temp);
    }

    while (studentHead) {
        STUDENT* temp = studentHead;
        studentHead = studentHead->next;
        free(temp);
    }

    while (bookHead) {
    BOOK* tempBook = bookHead;
    bookHead = bookHead->next;
        while (tempBook->copies) {
            BOOKCOPY* tempCopy = tempBook->copies;
            tempBook->copies = tempBook->copies->next;
            free(tempCopy);
        }
        free(tempBook);
    }

    while (bookWriterHead) {
        BOOKWRITER* temp = bookWriterHead;
        bookWriterHead = bookWriterHead->next;
        free(temp);
    }


    while (borrowRecordHead) {
        BORROWRECORD* temp = borrowRecordHead;
        borrowRecordHead = borrowRecordHead->next;
        free(temp);
    }

    return 0;
}


int menu(WRITER** writerHead, STUDENT** studentHead, BOOK** bookHead, BOOKWRITER** bookWriterHead, BORROWRECORD** borrowRecordHead){
    int choice;
    int check = 1;

    AddFunc    genericAdd;
    ListFunc   genericList;
    DeleteFunc genericDelete;
    UpdateFunc genericUpdate;

    do{
        printf("\n-------------------------------------------\n");
        printf("Kutuphane sistemine hosgeldiniz!\n");
        printf("Yapabileceginiz islemler:\n\n");
        printf("0.Programdan cikis\n");
        printf("\nOgrenci islemleri:\n1.Ogrenci ekle\n2.Ogrenci sil\n3.Ogrenci guncelle\n4.Ogrenci Bilgisi Goruntule\n5.Kitap teslim etmemis ogrencileri goruntule\n6.Cezali ogrencileri listele\n7.Tum ogrencileri listele\n8.Kitap Odunc Al\n9.Kitap Teslim Et\n\n");
        printf("Kitap islemleri:\n10.Kitap ekle\n11.Kitap sil\n12.Kitap guncelle\n13.Kitap Bilgisi Goruntule\n14.Raftaki kitaplari listele\n15.Zamaninda Teslim edilmeyen kitaplari listele\n16.Kitap-Yazar Eslestir\n17.Kitabin Yazarini Guncelle\n18.Butun kitaplari listele\n\n");
        printf("Yazar islemleri:\n19.Yazar ekle\n20.Yazar sil\n21.Yazar guncelle\n22.Yazar Bilgisi Goruntule\n23.Tum yazarlari Goruntule\n\n");
        printf("-------------------------------------------\n");
        printf("\nYapmak istediginiz islemi giriniz: ");
        scanf("%d", &choice);

        switch(choice){

            case 0:
                printf("Programdan cikiliyor...\n");
                check = 0;
                break;
            
            case 1:
                genericAdd = addStudent;
                *studentHead = (STUDENT*)genericAdd(*studentHead);
                saveStudentsCSV(*studentHead, "Ogrenciler.csv");
                break;
            
            case 2:
                genericDelete = deleteStudent;
                *studentHead = (STUDENT*)genericDelete(*studentHead);
                saveStudentsCSV(*studentHead, "Ogrenciler.csv");
                break;
            
            case 3:
                genericUpdate = updateStudent;
                genericUpdate(*studentHead);
                saveStudentsCSV(*studentHead, "Ogrenciler.csv");
                break;
            
            case 4:
                showStudentInfo(*studentHead, *borrowRecordHead);
                break;
            
            case 5:
                listStudentsWithUnreturnedBooks(*studentHead, *borrowRecordHead);
                break;
            
            case 6:
                listPenalizedStudents(*studentHead);
                break;
            
            case 7:
                genericList = listStudents;
                genericList(*studentHead);
                break;
            
            case 8:
                borrowBook(*studentHead, *bookHead, borrowRecordHead);
                saveBorrowRecordsCSV(*borrowRecordHead, "OduncKayitlari.csv");
                saveBookCopiesCSV(*bookHead, "KitapKopyalari.csv");
                break;
            
            case 9:
                returnBook(*studentHead, *bookHead, borrowRecordHead);
                saveBorrowRecordsCSV(*borrowRecordHead, "OduncKayitlari.csv");
                saveBookCopiesCSV(*bookHead, "KitapKopyalari.csv");
                break;
            
            case 10:
                genericAdd = addBook;
                *bookHead = (BOOK*)genericAdd(*bookHead);
                saveBooksCSV(*bookHead, "Kitaplar.csv");
                saveBookCopiesCSV(*bookHead, "KitapKopyalari.csv");
                break;
            
            case 11:
                genericDelete = deleteBook;
                *bookHead = (BOOK*)genericDelete(*bookHead);
                saveBooksCSV(*bookHead, "Kitaplar.csv");
                saveBookCopiesCSV(*bookHead, "KitapKopyalari.csv");
                break;

            case 12:
                genericUpdate = updateBook;
                genericUpdate(*bookHead);
                saveBooksCSV(*bookHead, "Kitaplar.csv");
                break;
            
            case 13:
                showBookInfo(*bookHead);
                break;
            
            case 14:
                genericList = (ListFunc)listBooksOnShelf;
                genericList(*bookHead);
                break;
            
            case 15:
                genericList = (ListFunc)listOverdueBooks;
                genericList(*borrowRecordHead);
                break;
            
            case 16:
                genericAdd = (AddFunc)addBookWriter;
                *bookWriterHead =(BOOKWRITER*)genericAdd(*bookWriterHead);
                saveBookWriterCSV(*bookWriterHead, "KitapYazar.csv");
                break;
            
            case 17:
                genericUpdate = updateBookWriter;
                genericUpdate(*bookWriterHead);
                saveBookWriterCSV(*bookWriterHead, "KitapYazar.csv");
                break;

            case 18:
                genericList = listBooks;
                genericList(*bookHead);
                break;
            
            case 19:
                genericAdd = addWriter;
                *writerHead = (WRITER*)genericAdd(*writerHead);
                saveWritersCSV(*writerHead, "Yazarlar.csv");
                break;
            
            case 20:
                *writerHead = (WRITER*)deleteWriter(*writerHead, bookWriterHead);
                saveWritersCSV(*writerHead, "Yazarlar.csv");
                saveBookWriterCSV(*bookWriterHead, "KitapYazar.csv");
                break;
            
            case 21:
                genericUpdate = updateWriter;
                genericUpdate(*writerHead);
                saveWritersCSV(*writerHead, "Yazarlar.csv");
                break;
            
            case 22:
                showWriterInfo(*writerHead, *bookWriterHead, *bookHead);
                break;

            case 23:
                genericList = listWriters;
                genericList(*writerHead);
                break;

            default:
                printf("0-23 arasi bir sayi girmelisiniz!\n");
        } 

    }while(choice != 0);

    return check;
}

void getCurrentDate(char* dateBuffer) {
    time_t t = time(NULL);
    struct tm tm_info = *localtime(&t);
    sprintf(dateBuffer, "%02d.%02d.%d", tm_info.tm_mday, tm_info.tm_mon + 1, tm_info.tm_year + 1900);
}

int parseDateComponent(const char* dateStr, int component) {
    char temp[11];
    char* token;
    char* rest = temp;
    int i;
    strncpy(temp, dateStr, 10);
    temp[10] = '\0';

    for (i = 0; i <= component; ++i) {
        if (i == 0)
            token = strtok(rest, ".");
        else
            token = strtok(NULL, ".");
        if (token == NULL && i < component) return 0;
    }

    if (token != NULL){
        return atoi(token);
    }else{
        return 0;
    }

}

int calculateDateDifferenceInDays(const char* startDateStr, const char* endDateStr) {
    struct tm start_tm = {0}, end_tm = {0};
    time_t start_time, end_time;
    double difference;

    int startDay;
    int startMonth;
    int startYear; 
    int endDay;
    int endMonth;
    int endYear;

    long int d1;
    long int d2;

    if (sscanf(startDateStr, "%d.%d.%d", &start_tm.tm_mday, &start_tm.tm_mon, &start_tm.tm_year) == 3 &&
        sscanf(endDateStr, "%d.%d.%d", &end_tm.tm_mday, &end_tm.tm_mon, &end_tm.tm_year) == 3) {
        
        start_tm.tm_mon -= 1; 
        start_tm.tm_year -= 1900; 
        end_tm.tm_mon -= 1;
        end_tm.tm_year -= 1900;

        start_time = mktime(&start_tm);
        end_time = mktime(&end_tm);

        if (start_time != -1 && end_time != -1) {
            difference = difftime(end_time, start_time) / (60 * 60 * 24);
            return (int)difference;
        }
    }
    
    startDay = parseDateComponent(startDateStr, 0);
    startMonth = parseDateComponent(startDateStr, 1);
    startYear = parseDateComponent(startDateStr, 2);
    endDay = parseDateComponent(endDateStr, 0);
    endMonth = parseDateComponent(endDateStr, 1);
    endYear = parseDateComponent(endDateStr, 2);

    if (startYear == 0 || endYear == 0) return 0;

    d1 = startYear * 365L + startMonth * 30L + startDay;
    d2 = endYear * 365L + endMonth * 30L + endDay;

    return (int)(d2 - d1);
}

void* addWriter(void* head){
    char name[50];
    char surname[50];

    WRITER* newNode;

    printf("Eklemek istediginiz yazarin adini giriniz: ");
    while(getchar() != '\n');
    fgets(name, sizeof(name), stdin);
    name[strcspn(name, "\n")] = 0;
    printf("Eklemek istediginiz yazarin soyadini giriniz: ");
    fgets(surname, sizeof(surname), stdin);
    surname[strcspn(surname, "\n")] = 0;

    newNode = (WRITER*)malloc(sizeof(WRITER));
    newNode->base.id = getNextWriterID(head);
    strcpy(newNode->base.name, name);
    strcpy(newNode->base.surname, surname);
    newNode->next = (WRITER*)head;
    return newNode;
}

int getNextWriterID(WRITER* head) {
    int maxID = 0;
    WRITER* curr = head;
    while (curr != NULL) {
        if (curr->base.id > maxID)
            maxID = curr->base.id;
        curr = curr->next;
    }
    return maxID + 1;
}

void* deleteWriter(void* head, BOOKWRITER** bookWriterHead){
    int id;
    WRITER *curr, *prev;
    printf("Silmek istediginiz yazarin id'sini giriniz: ");
    scanf("%d", &id);

    updateBookWriterOnWriterDelete(bookWriterHead, id);

    curr = (WRITER*)head;
    prev = NULL;
    while (curr && curr->base.id != id) {
        prev = curr;
        curr = curr->next;
    }

    if (curr == NULL){
        return head;
    }

    if (prev == NULL){
        head = curr->next;
    }else{
        prev->next = curr->next;
    }

    free(curr);
    return head;
}

void updateWriter(void* head){
    int id, flag = 0;
    char name[50];
    char surname[50];

    WRITER* curr;

    printf("Guncellemek istediginiz yazarin id'sini giriniz: ");
    scanf("%d", &id);
    printf("Yazarin yeni ismini giriniz: ");
    while(getchar() != '\n');
    fgets(name, sizeof(name), stdin);
    name[strcspn(name, "\n")] = 0;
    printf("Yazarin yeni soyadini giriniz: ");
    fgets(surname, sizeof(surname), stdin);
    surname[strcspn(surname, "\n")] = 0;

    curr = (WRITER*)head;
    while (curr != NULL && flag == 0) {
        if (curr->base.id == id) {
            strcpy(curr->base.name, name);
            strcpy(curr->base.surname, surname);
            flag = 1;
        }
        curr = curr->next;
    }
}

void listWriters(void* head){
    WRITER* curr = (WRITER*)head;
    while (curr != NULL) {
        printf("%d,%s,%s\n", curr->base.id, curr->base.name, curr->base.surname);
        curr = curr->next;
    }
}

void saveWritersCSV(WRITER* head, const char* filename) {
    FILE* f = fopen(filename, "w");
    if (!f) {
        printf("Dosya acilamadi: %s\n", filename); 
        return; 
    }
    WRITER* curr = head;
    while (curr != NULL) {
        fprintf(f, "%d,%s,%s\n", curr->base.id, curr->base.name, curr->base.surname);
        curr = curr->next;
    }
    fclose(f);
}

void showWriterInfo(WRITER* writerHead, BOOKWRITER* bwHead, BOOK* bookHead) {
    int writerID, found;
    WRITER* w = writerHead;
    BOOKWRITER* bw = bwHead;
    BOOK* b;

    printf("Bilgilerini gormek istediginiz yazarin id'sini giriniz: ");
    scanf("%d", &writerID);

    while (w && w->base.id != writerID){
        w = w->next;
    }

    if (w == NULL) {
        printf("%d namarali yazar bulunamadi.\n", writerID);
        return;
    }
    printf("Yazar Bilgisi: %d, %s, %s\n", w->base.id, w->base.name, w->base.surname);
    printf("Yazilan Kitaplar:\n");

    found = 0;
    while (bw != NULL) {
        if (bw->writerID == writerID) {
            b = findBookByISBN(bookHead, bw->isbn);
            if (b) {
                printf("  ISBN: %s\t\tIsim: %s\n", b->isbn, b->name);
                found = 1;
            }
        }
        bw = bw->next;
    }

    if (!found){
        printf("Bu yazarin kitabi bulunamadi.\n");
    }
}

void* addStudent(void* head){
    int id;
    char name[50], surname[50];

    STUDENT* newNode;

    printf("Ogrencinin adi: ");
    while(getchar() != '\n');
    fgets(name, sizeof(name), stdin);
    name[strcspn(name, "\n")] = 0;
    printf("Ogrencinin Soyadi: ");
    fgets(surname, sizeof(surname), stdin);
    surname[strcspn(surname, "\n")] = 0;
    printf("8 haneli Ogrenci numarasi: ");
    do{
        scanf("%d", &id);
    }while(id < 10000000 || id > 99999999);

    newNode = (STUDENT*)malloc(sizeof(STUDENT));
    newNode->base.id = id;
    strcpy(newNode->base.name, name);
    strcpy(newNode->base.surname, surname);
    newNode->point = 100;
    newNode->next = (STUDENT*)head;
    newNode->prev = NULL;
    if(head != NULL){
        ((STUDENT*)head)->prev = newNode;
    }
    return newNode;
}

void* deleteStudent(void* head){
    int id;
    STUDENT *curr, *prev;

    printf("Silmek istediginiz ogrencinin numarasini giriniz: ");
    scanf("%d", &id);

    curr = (STUDENT*)head;
    prev = NULL;
    while (curr && curr->base.id != id) {
        curr = curr->next;
    }
    if (curr == NULL){
        return head;
    }

    if (curr->prev != NULL){
        curr->prev->next = curr->next;
    }else{
        head = curr->next;
    }

    if(curr->next != NULL){
        curr->next->prev = curr->prev;
    }
    free(curr);

    printf("%d numarali ogrenci basariyla silindi.", id);
    return head;
}

void updateStudent(void* head) {
    int id, flag = 0;
    char name[50];
    char surname[50];

    STUDENT* curr;

    printf("Guncellemek istediginiz ogrencinin numarasini giriniz: ");
    scanf("%d", &id);
    printf("Ogrencinin yeni ismini giriniz: ");
    while(getchar() != '\n');
    fgets(name, sizeof(name), stdin);
    name[strcspn(name, "\n")] = 0;
    printf("Ogrencinin yeni soyadini giriniz: ");
    fgets(surname, sizeof(surname), stdin);
    surname[strcspn(surname, "\n")] = 0;

    curr = (STUDENT*)head;
    while (curr != NULL && flag == 0) {
        if (curr->base.id == id) {
            strcpy(curr->base.name, name);
            strcpy(curr->base.surname, surname);
            flag = 1;
        }
        curr = curr->next;
    }
}


void listStudents(void* head){
    STUDENT* curr = (STUDENT*)head;
    while (curr != NULL) {
        printf("%d,%s,%s,%d\n", curr->base.id, curr->base.name, curr->base.surname, curr->point);
        curr = curr->next;
    }
}

STUDENT* findStudent(STUDENT* head, int studentID) {
    STUDENT* curr = head;
    while (curr != NULL) {
        if (curr->base.id == studentID){
            return curr;
        }
        curr = curr->next;
    }
    return NULL;
}

void listStudentsWithUnreturnedBooks(STUDENT* studentHead, BORROWRECORD* borrowHead) {
    int found = 0, hasUnreturned;
    STUDENT* s = studentHead;
    BORROWRECORD* br;

    printf("Aldigi kitaplari geri getirmemis ogrenciler:\n");

    while (s != NULL) {
        hasUnreturned = 0;
        br = borrowHead;
        while (br != NULL && !hasUnreturned) {
            if (br->studentID == s->base.id && br->status == 0) {
                hasUnreturned = 1;
            }
            br = br->next;
        }
        if (hasUnreturned) {
            printf("  %d\t\t%s\t\t%s\n", s->base.id, s->base.name, s->base.surname);
            found = 1;
        }
        s = s->next;
    }
    if (!found){
        printf("Kitap teslim etmeyen ogrenci bulunamadi\n");
    }
}

void listPenalizedStudents(STUDENT* studentHead) {
    int found = 0;
    STUDENT* s = studentHead;

    printf("Cezali Ogrenciler:\n");

    while (s != NULL) {
        if (s->point < 0) {
            printf("  %d\t\t%s\t\t%s\t\tPuan: %d\n", s->base.id, s->base.name, s->base.surname, s->point);
            found = 1;
        }
        s = s->next;
    }
    if (!found){
        printf("Cezali ogrenci bulunamadi\n");
    }

}

void showStudentInfo(STUDENT* studentHead, BORROWRECORD* borrowHead) {
    int studentID, found;
    BORROWRECORD* br = borrowHead;
    STUDENT* s;
    printf("Goruntulemek istediginiz ogrencinin numarasini giriniz: ");
    scanf("%d", &studentID);

    s = findStudent(studentHead, studentID);
    if (!s) {
        printf("%d numarali ogrenci bulunamadi.\n", studentID);
        return;
    }
    printf("Ogrenci bilgisi: %d, %s, %s, Puan: %d\n", s->base.id, s->base.name, s->base.surname, s->point);
    printf("Odunc Alma Kaydi:\n");
    found = 0;
    while (br != NULL) {
        if (br->studentID == studentID) {
            if(br->status == 0){
                printf("  Kitap Etiketi: %s\t\tDurum: %s\t\tTarih: %s\n", br->bookLabel, "Borrowed", br->date);
            }else{
                printf("  Kitap Etiketi: %s\t\tDurum: %s\t\tTarih: %s\n", br->bookLabel, "Returned", br->date);
            }
            found = 1;
        }
        br = br->next;
    }
    if (!found){
         printf("Odunc Alma Kaydi bulunamadi\n");
    }

}

void saveStudentsCSV(STUDENT* studentHead, const char* filename) {
    FILE* f = fopen(filename, "w");
    STUDENT* curr = studentHead;

    if (!f) { 
        printf("Dosya acilamadi: %s\n", filename); 
        return; 
    }

    while (curr != NULL) {
        fprintf(f, "%d,%s,%s,%d\n", curr->base.id, curr->base.name, curr->base.surname, curr->point);
        curr = curr->next;
    }
    fclose(f);
}

void* addBook(void* head){
    char name[100];
    char isbn[20];
    int copyCount, i;
    BOOKCOPY* newCopy;
    BOOK* newBook;

    printf("Eklemek istedginiz kitabin adini giriniz: ");
    while(getchar() != '\n');
    fgets(name, sizeof(name), stdin);
    name[strcspn(name, "\n")] = 0;
    printf("Eklemek istedginiz kitabin ISBN numarasini giriniz: ");
    fgets(isbn, sizeof(isbn), stdin);
    isbn[strcspn(isbn, "\n")] = 0;
    printf("Eklemek istedginiz kitabin kopya sayisini giriniz: ");
    scanf("%d", &copyCount);

    newBook = (BOOK*)malloc(sizeof(BOOK));
    if (!newBook) { 
        printf("Gerekli yer ayrilamadi!\n"); 
        return NULL; 
    }
    strncpy(newBook->name, name, 99); newBook->name[99] = '\0';
    strncpy(newBook->isbn, isbn, 19); newBook->isbn[19] = '\0';
    newBook->copyCount = copyCount;
    newBook->copies = NULL;
    newBook->next = (BOOK*)head;

    for (i = 0; i < copyCount; i++) {
        newCopy = (BOOKCOPY*)malloc(sizeof(BOOKCOPY));
        if (!newCopy) { 
            printf("Gerekli yer ayrilamadi!\n"); 
            return NULL; 
        }
        sprintf(newCopy->label, "%s_%d", newBook->isbn, i);
        newCopy->borrowerID = -1;
        newCopy->next = newBook->copies;
        newBook->copies = newCopy;
    }
    return newBook;
}

void* deleteBook(void* head) {
    char isbn[20];
    BOOK *curr, *prev;
    BOOKCOPY *copy, *temp;
    printf("Silmek istediginiz kitabin ISBN numarasini giriniz: ");
    scanf("%s", isbn);

    curr = (BOOK*)head;
    prev = NULL;
    while (curr != NULL && strcmp(curr->isbn, isbn) != 0) {
        prev = curr;
        curr = curr->next;
    }
    if (curr == NULL) {
        printf("Kitap bulunamadi.\n");
        return head;
    }

    copy = curr->copies;
    while (copy) {
        temp = copy;
        copy = copy->next;
        free(temp);
    }

    if (prev == NULL){
        head = curr->next;
    }else{
        prev->next = curr->next;
    }

    free(curr);
    printf("%s numarali kitap ve butun kopyalari silindi.\n", isbn);
    return head;
}

void updateBook(void* head) {
    char isbn[20];
    char newName[100];
    BOOK* curr;

    printf("Guncellemek istediginiz kitabin ISBN numarasini giriniz: ");
    while(getchar() != '\n');
    fgets(isbn, sizeof(isbn), stdin);
    isbn[strcspn(isbn, "\n")] = 0;

    curr = (BOOK*)head;
    while (curr != NULL) {
        if (strcmp(curr->isbn, isbn) == 0) {
            printf("Yeni kitap adini giriniz: ");
            fgets(newName, sizeof(newName), stdin);
            newName[strcspn(newName, "\n")] = 0;
            strncpy(curr->name, newName, 99);
            curr->name[99] = '\0';
            printf("Kitap bilgisi guncellendi.\n");
            return;
        }
        curr = curr->next;
    }
    printf("Kitap bulunamadi.\n");
}

void listBooks(void* head) {
    BOOK* curr = (BOOK*)head;
    BOOKCOPY* c;

    printf("Kitaplar:\n");
    if (curr == NULL){ 
        printf("Listelenmis kitap yok!\n"); 
        return; 
    }
    while (curr != NULL) {
        printf("ISBN: %s\t\tIsim: %s\t\tKopya Sayisi: %d\n", curr->isbn, curr->name, curr->copyCount);
        c = curr->copies;
        if (c == NULL){
            printf("Bu kitabin kopyalari yok\n");
        }

        while (c != NULL) {
            if(c->borrowerID == -1){
                printf("Etiket: %s\t\tDurum: %s\t\tBorrowerID: %d\n", c->label, "Rafta", c->borrowerID);
            }else{
                printf("Etiket: %s\t\tDurum: %s\t\tBorrowerID: %d\n", c->label, "Odunc Alinmis", c->borrowerID);
            }
            c = c->next;
        }
        curr = curr->next;
    }
}

BOOK* findBookByISBN(BOOK* head, const char* isbn) {
    BOOK* curr = head;
    while (curr != NULL) {
        if (strcmp(curr->isbn, isbn) == 0){
            return curr;
        }
        curr = curr->next;
    }
    return NULL;
}

BOOKCOPY* findBookCopyByLabel(BOOK* bookHead, const char* label) {
    BOOK* currBook = bookHead;
    BOOKCOPY* currCopy;

    while (currBook != NULL) {
        currCopy = currBook->copies;
        while (currCopy != NULL) {
            if (strcmp(currCopy->label, label) == 0) return currCopy;
            currCopy = currCopy->next;
        }
        currBook = currBook->next;
    }
    return NULL;
}

void listBooksOnShelf(BOOK* bookHead) {
    int found = 0;
    BOOK* b = bookHead;
    BOOKCOPY* c;

    printf("Rafta Olan Kitaplar:\n");
    while (b != NULL) {
        c = b->copies;
        while(c != NULL) {
            if (c->borrowerID == -1) {
                printf("  ISBN: %s\t\tIsim: %s\t\tEtiket: %s\n", b->isbn, b->name, c->label);
                found = 1;
            }
            c = c->next;
        }
        b = b->next;
    }
    if (!found) printf("Rafta kitap bulunamadi!\n");
}

void listOverdueBooks(BORROWRECORD* borrowHead) {
    char currentDate[11];
    BORROWRECORD* br = borrowHead;
    int days, found = 0;
    
    getCurrentDate(currentDate);

    printf("15 gun icinde iade edilmemis kitaplar:\n");
    while (br != NULL) {
        if (br->status == 0) {
            days = calculateDateDifferenceInDays(br->date, currentDate);
            if (days > 15) {
                printf("  Etiket: %s\t\tStudentID: %d\t\tOdunc alinan tarih: %s\t\tGunler: %d\n", br->bookLabel, br->studentID, br->date, days);
                found = 1;
            }
        }
        br = br->next;
    }
    if (!found){ 
        printf("Iade suresi dolan kitap bulunamadi!\n");
    }

}

void showBookInfo(BOOK* bookHead) {
    char bookName[100];
    BOOK* b = bookHead;
    BOOKCOPY* c;

    printf("Listelemek istediginiz kitabin ismini giriniz: ");
    while(getchar() != '\n');
    fgets(bookName, sizeof(bookName), stdin);
    bookName[strcspn(bookName, "\n")] = 0;

    while (b != NULL) {
        if (strcmp(b->name, bookName) == 0) {
            printf("Kitap Bilgisi: ISBN: %s, Isim: %s, Kopya Sayisi: %d\n", b->isbn, b->name, b->copyCount);
            c = b->copies;
            while (c != NULL) {
                if(c->borrowerID == -1){
                    printf("  Etiket: %s\t\tDurum: %s\t\tBorrowerID: %d\n", c->label,"On Shelf", c->borrowerID);
                }else{
                    printf("  Etiket: %s\t\tDurum: %s\t\tBorrowerID: %d\n", c->label, "Borrowed" , c->borrowerID);
                }
                c = c->next;
            }
            return;
        }
        b = b->next;
    }
    printf("'%s' isminde kitap bulunamadi.\n", bookName);
}

void saveBooksCSV(BOOK* head, const char* filename) {
    FILE* f = fopen(filename, "w");
    BOOK* curr = head;

    if (!f) { 
        printf("Dosya acilamadi: %s\n", filename); 
        return; 
    }

    while (curr != NULL) {
        fprintf(f, "%s,%s,%d\n", curr->isbn, curr->name, curr->copyCount);
        curr = curr->next;
    }
    fclose(f);
}

void saveBookCopiesCSV(BOOK* bookHead, const char* filename){
    FILE* f = fopen(filename, "w");
    BOOK* b = bookHead;
    BOOKCOPY* c;
    
    if (!f) { 
        printf("Dosya acilamadi: %s\n", filename); 
        return; 
    }

    while(b != NULL) {
        c = b->copies;
        while (c != NULL) {
            if (c->borrowerID == -1){
                fprintf(f, "%s, Rafta\n", c->label);
            }else{
                fprintf(f, "%s, %d\n", c->label, c->borrowerID);
            }

            c = c->next;
        }
        b = b->next;
    }
    fclose(f);
}

BOOKWRITER* addBookWriter(BOOKWRITER* head) {
    char isbn[20];
    int writerID;
    BOOKWRITER* newNode;

    printf("Eslestirmek istedginiz kitabin ISBN numarasisini giriniz: ");
    scanf("%13s", isbn);
    printf("Eslestirmek istedginiz kitabin yazarinin numarasini giriniz: ");
    scanf("%d", &writerID);

    newNode = (BOOKWRITER*)malloc(sizeof(BOOKWRITER));
    if (newNode == NULL) { 
        printf("Gerekli yer ayrilamadi!\n"); 
        return NULL;
    }
    strncpy(newNode->isbn, isbn, 19); newNode->isbn[19] = '\0';
    newNode->writerID = writerID;
    newNode->next = head;
    return newNode;
}

void updateBookWriter(void* head) {
    char isbn[20];
    int newWriterID, found = 0;
    BOOKWRITER* curr;

    printf("Guncellemek istediginiz kitabin ISBN numarasini giriniz: ");
    scanf("%s", isbn);
    printf("Yeni yazar ID'sini giriniz: ");
    scanf("%d", &newWriterID);

    curr = (BOOKWRITER*)head;
    while (curr != NULL) {
        if (strcmp(curr->isbn, isbn) == 0) {
            curr->writerID = newWriterID;
            found = 1;
            printf("Kitap-yazar eslestirmesi guncellendi.\n");
        }
        curr = curr->next;
    }

    if (!found) {
        printf("Belirtilen ISBN ile eslesen kitap-yazar kaydi bulunamadi.\n");
    }
}

void updateBookWriterOnWriterDelete(BOOKWRITER** head, int deletedWriterID) {
    BOOKWRITER* curr = *head;
    BOOKWRITER* prev = NULL;
    BOOKWRITER* toDelete;

    while (curr != NULL) {
        if (curr->writerID == deletedWriterID) {
            toDelete = curr;
            if (prev) {
                prev->next = curr->next;
            } else {
                *head = curr->next;
            }
            curr = curr->next;
            free(toDelete);
        } else {
            prev = curr;
            curr = curr->next;
        }
    }
}

void listBookWriters(BOOKWRITER* head) {
    BOOKWRITER* curr = head;

    printf("Kitap-Yazar Iliskileri:\n");
    if (curr == NULL) { 
        printf("Kitap-Yazar iliskisi bulunamadi!\n"); 
        return; 
    }

    while (curr != NULL) {
        printf("  ISBN: %s, Yazar Numarasi: %d\n", curr->isbn, curr->writerID);
        curr = curr->next;
    }
}

void saveBookWriterCSV(BOOKWRITER* head, const char* filename) {
    FILE* f = fopen(filename, "w");
    if (!f) { 
        printf("Dosya acilamadi: %s\n", filename); 
        return; 
    }
    BOOKWRITER* curr = head;

    while (curr != NULL) {
        fprintf(f, "'%s,%d\n", curr->isbn, curr->writerID);
        curr = curr->next;
    }
    fclose(f);
}

BORROWRECORD* addBorrowRecordToList(BORROWRECORD* head, const char* bookLabel, int studentID, int status, const char* date) {
    BORROWRECORD* newNode = (BORROWRECORD*)malloc(sizeof(BORROWRECORD));

    if (newNode == NULL) { 
        printf("Gerekli yer ayrilamadi!\n"); 
        return NULL;  
    }

    strncpy(newNode->bookLabel, bookLabel, 29); newNode->bookLabel[29] = '\0';
    newNode->studentID = studentID;
    newNode->status = status;
    strncpy(newNode->date, date, 10); newNode->date[10] = '\0';
    newNode->next = head;
    return newNode;
}

void borrowBook(STUDENT* studentHead, BOOK* bookHead, BORROWRECORD** borrowRecordHead) {
    int studentID, flag = 0;
    char bookISBN[20];
    char currentDate[11];
    STUDENT* student;
    BOOK* book;
    BOOKCOPY* availableCopy;
    BOOKCOPY* currentCopy;

    getCurrentDate(currentDate);

    printf("Kitap odunc almak isteyen ogrencinin numarasi: ");
    scanf("%d", &studentID);
    printf("Odunc almak istediginiz kitabin ISBN numarasi: ");
    scanf("%19s", bookISBN);

    student = findStudent(studentHead, studentID);
    if (!student) {
        printf("%d numarali ogrenci bulunamadi!\n", studentID);
        return;
    }
    if (student->point < 0) {
        printf("%s %s adli ogrenci (ID: %d) eksi puana sahip (%d) ve kitap odunc alamaz.\n", student->base.name, student->base.surname, studentID, student->point);
        return;
    }

    book = findBookByISBN(bookHead, bookISBN);
    if (!book) {
        printf("%s ISBN numarali kitap bulunamadi.\n", bookISBN);
        return;
    }

    availableCopy = NULL;
    currentCopy = book->copies;
    while (currentCopy && flag == 0) {
        if (currentCopy->borrowerID == -1) { 
            availableCopy = currentCopy;
            flag = 1;
        }
        currentCopy = currentCopy->next;
    }

    if (availableCopy) {
        availableCopy->borrowerID = studentID;
        *borrowRecordHead = addBorrowRecordToList(*borrowRecordHead, availableCopy->label, studentID, 0, currentDate);
        printf("Islem Basarili:'%s' adli kitap (Etiket: %s) %s %s adli ogrenci (ID: %d) tarafindan %s tarihinde alindi.\n", book->name, availableCopy->label, student->base.name, student->base.surname, studentID, currentDate);
    } else {
        printf("Islem Basarisiz:'%s' kitabinin (ISBN: %s) bosta kopyasi yok.\n", book->name, bookISBN);
    }
}

void returnBook(STUDENT* studentHead, BOOK* bookHead, BORROWRECORD** borrowRecordHead) {
    int studentID, daysDifference, flag = 0;
    char bookLabel[25];
    char currentDate[11];
    STUDENT* student;
    BOOKCOPY* copyToReturn;
    BORROWRECORD* br_iter;
    char borrowDate[11];
    BORROWRECORD* lastBorrowRecordForThisCopy;


    getCurrentDate(currentDate);

    printf("Kitap iade etmek isteyen ogrencinin numarasi: ");
    scanf("%d", &studentID);
    printf("Iade almak istediginiz kitap etiketi: ");
    scanf("%24s", bookLabel);

    student = findStudent(studentHead, studentID);
    if (!student) {
        printf("%d numarali ogrenci bulunamadi.\n", studentID);
        return;
    }

    copyToReturn = findBookCopyByLabel(bookHead, bookLabel);
    if (!copyToReturn) {
        printf("%s etiketli kitap bulunamadi.\n", bookLabel);
        return;
    }

    if (copyToReturn->borrowerID != studentID && copyToReturn->borrowerID != -1) {
         printf("%s etiketli kitap %d numarali ogrenci tarafindan alinmamis ya da zaten rafta. Su anki sahibi: %d.\n", bookLabel, studentID, copyToReturn->borrowerID);
        return;
    }
    if (copyToReturn->borrowerID == -1) {
        printf("%s etiketli kitap zaten rafta.\n", bookLabel);
        return;
    }


    br_iter = *borrowRecordHead;
    borrowDate[0] = '\0';
    lastBorrowRecordForThisCopy = NULL;

    while(br_iter && flag == 0){
        if(strcmp(br_iter->bookLabel, bookLabel) == 0 && br_iter->studentID == studentID && br_iter->status == 0){
            strcpy(borrowDate, br_iter->date);
            lastBorrowRecordForThisCopy = br_iter;
            br_iter->status = 1;
            flag = 1;
        }
        br_iter = br_iter->next;
    }
    
    copyToReturn->borrowerID = -1; 

    if(strlen(borrowDate) > 0){
        daysDifference = calculateDateDifferenceInDays(borrowDate, currentDate);
        printf("Kitap %s tarihinde odunc alinmis, %s tarihinde iade edilmis. Gun farki: %d.\n", borrowDate, currentDate, daysDifference);
        if (daysDifference > 15) {
            student->point -= 10;
            printf("%s %s  adli ogrenci (ID: %d) gec iade yuznden -10 puan cezalandirildi. Yeni Puani: %d.\n", student->base.name, student->base.surname, studentID, student->point);
        }
    } else {
        printf("Warning: Could not find original borrow record for %s by student %d to calculate penalty. Book returned without penalty calculation.\n", bookLabel, studentID);
    }
    
    *borrowRecordHead = addBorrowRecordToList(*borrowRecordHead, bookLabel, studentID, 1, currentDate); 
    printf("%s etiketli kitap %s %s (ID: %d) tarafindan cezasiz bir sekilde %s tarihinde iade edildi.\n", bookLabel, student->base.name, student->base.surname, studentID, currentDate);
}


void listBorrowRecords(BORROWRECORD* head) {
    BORROWRECORD* curr = head;

    printf("Odunc alma kayitlari:\n");
    if (curr == NULL) { 
        printf("Odunc alma kaydi bulunamadi\n"); 
        return; 
    }
    printf("    Kitap Etiketi, Ogrenci Numarasi, Durum (0=Alinmis/1=İade), Tarih\n");
    while (curr != NULL) {
        if(curr->status == 0){
            printf("    %-15s, %-10d, %-20s, %s\n", curr->bookLabel, curr->studentID, "Alinmis", curr->date);
        }else{
            printf("    %-15s, %-10d, %-20s, %s\n", curr->bookLabel, curr->studentID, "İade", curr->date);
        }
        curr = curr->next;
    }
}

void saveBorrowRecordsCSV(BORROWRECORD* head, const char* filename) {
    FILE* f = fopen(filename, "w");
    if (!f) { 
        printf("Dosya acilamadi: %s\n", filename); 
        return; 
    }
    
    BORROWRECORD* curr = head;
    fprintf(f,"KitapEtiketNO,OgrenciID,IslemTuru,Tarih\n");
    while (curr != NULL) {
        fprintf(f, "%s,%d,%d,%s\n", curr->bookLabel, curr->studentID, curr->status, curr->date);
        curr = curr->next;
    }
    fclose(f);
}