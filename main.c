#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <windows.h>
#define MAX 1000000
#define MIN 0
#define FILE_EXT ".myf"
#define SIGNATURE "MY FILE KP9"
#define SIGN_LEN (sizeof(SIGNATURE))
#define SORT_BY_REGION 0
#define SORT_BY_AREA 1
#define SORT_BY_POPULATION 2
#define SORT_ASC 1
#define SORT_DESC 2
#define BRIGHT_YELLOW "\033[38;5;229m"
#define RESET "\033[0m"

typedef struct {
    char region[202];
    float area;
    int population;
} Record;

void create_str(char *, int, const char *);
int read_int(const char *, int, int);
float read_float(const char *, float, float);
int getFileName(char *, size_t);
int isFileValid(const char *);
int checkSignature(FILE *);
int numOfRecords(const char *, int *);
int delRecord(const char *, int);
int sortFile(const char *, int, int, int);
void bubbleSort(Record *, int, int, int);
int compareRec(const Record *, const Record *, int);
int insertSorted(const char*, int, int);
void insertRec(Record *, int, int, int);
int readFile(const char *);


int main() {
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
    printf(BRIGHT_YELLOW "                   Menu\n"
           "┌────────────────────┬─────────────────────┐\n"
           "│ File mode          │   Records mode      │\n"
           "│ 0 - create file    │   3 - create record │\n"
           "│ 1 - read file      │   4 - read record   │\n"
           "│ 2 - delete file    │   5 - edit record   │\n"
           "│                    │   6 - sort record   │\n"
           "│                    │   7 - paste record  │\n"
           "│                    │   8 - delete record │\n"
           "├────────────────────┴─────────────────────┤\n"
           "│ 9 - exit the program                     │\n"
           "│ 10 - show menu                           │\n"
           "└──────────────────────────────────────────┘\n" RESET);
    Record rec;
    long offset;
    int run = 1, countRecords, isSorted = 0, sortOrder, sortField;
    char fname[200] = "";
    FILE *f;

    while (run) {
        char text_choice[150];
        sprintf(text_choice,
            "Choose option (from the menu above):                    |  Current file: %s\n",
                strlen(fname) ? fname : "none");
        int choice = read_int(text_choice, 0, 10);

        switch (choice) {
            // Create file
            case 0:
                printf("Enter file name without extension:\n");
                while (!getFileName(fname, sizeof(fname)));
                f = fopen(fname, "rb");
              
                while (f) {
                    fclose(f);
                    printf("File already exists. Enter another name.\n");
                    while (!getFileName(fname, sizeof(fname)));
                    f = fopen(fname, "rb");
                }

                if (!(f = fopen(fname, "wb"))) { perror(fname);  strcpy(fname, ""); break; }

                if (fwrite(SIGNATURE, SIGN_LEN, 1, f) != 1) {
                    perror("fwrite"); strcpy(fname, ""); fclose(f); break;
                }
                printf("File %s created successfully\n", fname);
                isSorted = 0;
                fclose(f);
                break;
          
            // Read file
            case 1:
                if (strlen(fname) == 0) {
                    printf("There is no file name you are currently working with, enter one:\n");
                    char flag = 1;
                    while (flag) {
                        while (!getFileName(fname, sizeof(fname)));
                        if (!isFileValid(fname))
                            printf("Enter the file name again:\n");
                        else
                            flag = 0;
                    }
                    printf("File opened successfully\n");
                }
                else
                    if (!isFileValid(fname)) {
                        strcpy(fname, "");
                        break;
                    }
                if (!readFile(fname)) {
                    strcpy(fname, ""); break;
                }
                break;
          
            // Delete file
            case 2:
                if (strlen(fname) == 0) {
                    printf("There is no file name you are currently working with, enter one:\n");
                    char flag = 1;
                    while (flag) {
                        while (!getFileName(fname, sizeof(fname)));
                        if (!isFileValid(fname))
                            printf("Enter the file name again:\n");
                        else
                            flag = 0;
                    }
                }
                else
                    if (!isFileValid(fname)) {
                        strcpy(fname, "");
                        break;
                    }

                int ifdel = read_int("Enter 1 to delete current file or 0 to return to starting menu:\n", 0, 1);
                if (!ifdel)
                    break;
                int del = remove(fname);
                if (del == 0)
                    printf("File %s deleted successfully\n", fname);
                else
                    perror("File deletion error");
                isSorted = 0;
                strcpy(fname, "");
                break;
          
            // Appending record
            case 3:
                if (strlen(fname) == 0) {
                    printf("There is no file name you are currently working with\n");
                    break;
                }
                if (!(f = fopen(fname, "r+b"))) { perror(fname); strcpy(fname, ""); break; }
                if (!checkSignature(f)) {
                    printf("Invalid file format (wrong signature)\n"); fclose(f); strcpy(fname, ""); break;
                }

                create_str(rec.region, 200, "Enter the region: ");
                rec.area = read_float("Enter the area: ", MIN, MAX);
                rec.population = read_int("Enter the population: ", MIN, MAX);

                fseek(f, 0, SEEK_END);
                if (fwrite(&rec, sizeof(Record), 1, f) != 1) {
                    perror("fwrite"); fclose(f); strcpy(fname, ""); break;
                }
                printf("Record has been successfully appended\n");
                isSorted = 0;
                fclose(f);
                break;
          
            // Reading chosen record
            case 4:
                if (strlen(fname) == 0) {
                    printf("There is no file name you are currently working with\n");
                    break;
                }
                if (!(f = fopen(fname, "rb"))) { perror(fname);  strcpy(fname, ""); break; }
                if (!checkSignature(f)) {
                    printf("Invalid file format (wrong signature)\n"); fclose(f); strcpy(fname, ""); break;
                }
                if (!numOfRecords(fname, &countRecords)) { fclose(f); break; }
                if (countRecords < 1) {printf("No records to read\n"); fclose(f); break; }

                int readRec = read_int("Enter the number of record you want to read:\n", 1, 100000);
                while (readRec > countRecords || readRec <=0) {
                    printf("Invalid record number. Please try again:\n");
                    readRec = read_int("", 1 ,100000);
                }

                offset = SIGN_LEN + sizeof(Record)*(readRec-1);
                fseek(f, offset, SEEK_SET);
                if (fread(&rec, sizeof(Record), 1, f) == 1) {
                    printf("%d) Region: %s\n", readRec, rec.region);
                    printf("   Area: %.2f\n", rec.area);
                    printf("   Population: %d\n", rec.population);
                }
                else
                    perror("fread");
                fclose(f);
                break;
          
            // Edit chosen record (fwrite)
            case 5:
                if (strlen(fname) == 0) {
                    printf("There is no file name you are currently working with\n");
                    break;
                }
                if (!(f = fopen(fname, "r+b"))) { perror(fname);  strcpy(fname, ""); break; }
                if (!checkSignature(f)) {
                    printf("Invalid file format (wrong signature)\n"); fclose(f); strcpy(fname, ""); break;
                }
                if (!numOfRecords(fname, &countRecords)) { fclose(f); break; }
                if (countRecords < 1) {printf("No records to edit\n"); fclose(f); break; }

                int editRec = read_int("Enter the number of the record you want to edit:\n", 1, 100000);
                while (editRec > countRecords || editRec <=0) {
                    printf("Invalid record number. Please try again:\n");
                    editRec = read_int("", 1 ,100000);
                }

                create_str(rec.region, 200, "Enter the region: ");
                rec.area = read_float("Enter the area: ", MIN, MAX);
                rec.population = read_int("Enter the population: ", MIN, MAX);

                offset = SIGN_LEN + sizeof(Record)*(editRec-1);
                fseek(f, offset, SEEK_SET);
              
                if (fwrite(&rec, sizeof(Record), 1, f) != 1) {
                    perror("fwrite"); fclose(f); strcpy(fname, ""); break;
                }
                printf("The record has been successfully changed\n");
                isSorted = 0;
                fclose(f);
                break;
          
            // Sort file
            case 6:
                if (strlen(fname) == 0) {
                    printf("There is no file name you are currently working with\n");
                    break;
                }
                if (!(f = fopen(fname, "r+b"))) { perror(fname); strcpy(fname, ""); break; }
                if (!checkSignature(f)) {
                    printf("Invalid file format (wrong signature)\n"); fclose(f); strcpy(fname, ""); break;
                }
                if (!numOfRecords(fname, &countRecords)) { fclose(f); break; }
                if (countRecords < 1) {printf("No records to sort\n"); fclose(f); break; }

                sortOrder = read_int("ascending order: enter 1\ndiscending order: enter 2\n", 1, 2);
                sortField = read_int("0 - sort by region\n1 - sort by area\n2 - sort by population\n", 0, 2);
                printf("Sort order: %d  |  Field: %d\n", sortOrder, sortField);
                fclose(f);

                printf("Before sorting:\n");
                if (!readFile(fname)) {
                    strcpy(fname, ""); break; }

                if (!sortFile(fname, sortOrder, sortField, countRecords))
                    strcpy(fname, "");
                else
                    isSorted = 1;

                printf("\nAfter sorting:\n");
                if (!readFile(fname)) {
                    strcpy(fname, ""); break; }

                break;
          
            // Paste record
            case 7:
                if (strlen(fname) == 0) {
                    printf("There is no file name you are currently working with\n");
                    break;
                }
                if (isSorted) {
                    if (!insertSorted(fname, sortOrder, sortField))
                        strcpy(fname, "");
                }
                else
                    printf("File is not sorted. Sort it first (option 6).\n");
                break;
          
            // Delete record
            case 8:
                if (strlen(fname) == 0) {
                    printf("There is no file name you are currently working with\n");
                    break;
                }
                if (!(f = fopen(fname, "rb"))) { perror(fname);  strcpy(fname, ""); break; }
                if (!checkSignature(f)) {
                    printf("Invalid file format (wrong signature)\n"); fclose(f); strcpy(fname, ""); break;
                }
                if (!numOfRecords(fname, &countRecords)) { fclose(f); break; }
                if (countRecords < 1) {printf("No records to delete\n"); fclose(f); break; }
                fclose(f);

                if (delRecord(fname, countRecords))
                    printf("Record has been deleted successfully\n");
                break;
          
            // exit program
            case 9:
                run = 0;
                break;
          
            case 10:
                printf(BRIGHT_YELLOW "                   Menu\n"
                "┌────────────────────┬─────────────────────┐\n"
                "│ File mode          │   Records mode      │\n"
                "│ 0 - create file    │   3 - create record │\n"
                "│ 1 - read file      │   4 - read record   │\n"
                "│ 2 - delete file    │   5 - edit record   │\n"
                "│                    │   6 - sort record   │\n"
                "│                    │   7 - paste record  │\n"
                "│                    │   8 - delete record │\n"
                "├────────────────────┴─────────────────────┤\n"
                "│ 9 - exit the program                     │\n"
                "│ 10 - show menu                           │\n"
                "└──────────────────────────────────────────┘\n" RESET);
                break;
            default:
                break;
        }
    }

    return 0;
}

int getFileName(char *outName, const size_t size) {
    char buffer[1000];

    if (!fgets(buffer, sizeof(buffer), stdin))
        return 0;

    buffer[strcspn(buffer, "\n")] = '\0';

    if (strlen(buffer) == 0) {
        printf("File name cannot be empty.\nEnter file name without extension: ");
        return 0;
    }

    if (strchr(buffer, '\\') || strchr(buffer, '/')) {
        printf("Enter name only, without path:\n");
        return 0;
    }

    if (strchr(buffer, '.')) {
        printf("Enter file name WITHOUT extension (no dot):\n");
        return 0;
    }

    if (strlen(buffer) + strlen(FILE_EXT) + 1 > size) {
        printf("File name must be shorter than %llu characters.\n Enter file name without extension:\n", size);
        return 0;
    }

    sprintf(outName, "%s%s", buffer, FILE_EXT);
    return 1;
}

int isFileValid(const char *filename) {
    FILE *f = fopen(filename, "rb");

    if (!f) {
        perror(filename); return 0;
    }

    char buf[SIGN_LEN];
    size_t r = fread(buf, 1, SIGN_LEN, f);

    if (r != SIGN_LEN) {
        printf("File is corrupted or too small\n"); fclose(f); return 0;
    }

    if (memcmp(buf, SIGNATURE, SIGN_LEN) != 0) {
        printf("File signature is invalid\n"); fclose(f); return 0;
    }
    fclose(f);
    return 1;
}

int checkSignature(FILE *f) {
    char buf[SIGN_LEN];

    if (fseek(f, 0, SEEK_SET) != 0) return 0;
    if (fread(buf, 1, SIGN_LEN, f) != SIGN_LEN) return 0;

    return memcmp(buf, SIGNATURE, SIGN_LEN) == 0;
}

void create_str(char* str, const int size, const char *text) {
    char *p=NULL;

    while (p==NULL) {
        printf("%s", text);
        fgets(str, size+2, stdin);
        p = strchr(str,'\n');
        if (p!=NULL) {
            *p = '\0';
        }
        else {
            while (getchar()!='\n');
            printf("Too much letters (must be <= %d). Try again\n", size);
        }
    }
}

int read_int(const char *text, const int min, const int max) {
    int num;
    char buf = 0;
    char check = 1;
    do {
        printf("%s", text);
        if (scanf("%d%c", &num, &buf) == 2 && buf == '\n') {
            if (num < min || num > max) {
                printf("Value must be between %d and %d.\n", min, max);
            }
            else check = 0;
        }
        else {
            printf("You must enter an integer.\n");
            while (getchar() != '\n');
        }
    } while (check);
    return num;
}

float read_float(const char *text, float min, float max) {
    float num;
    char buf = 0;
    char check = 1;
    do {
        printf("%s", text);
        if (scanf("%f%c", &num, &buf) == 2 && buf == '\n') {
            if (num < min || num > max) {
                printf("Value must be between %.2f and %.2f. Try again\n", min, max);
            }
            else check = 0;
        }
        else {
            printf("You must enter a number. Try again\n");
            while (getchar() != '\n');
        }
    } while (check);
    return num;
}

int numOfRecords(const char *filename, int *outCount) {
    *outCount = 0;

    FILE *f = fopen(filename, "rb");
    if (!f) {
        perror("fopen");
        return 0;
    }

    if (fseek(f, 0, SEEK_END) != 0) {
        perror("fseek");
        fclose(f);
        return 0;
    }

    long size = ftell(f);
    if (size < 0) {
        perror("ftell");
        fclose(f);
        return 0;
    }

    long count = (size - SIGN_LEN) / (long)sizeof(Record);

    *outCount = (int)count;
    fclose(f);
    return 1;
}

int delRecord(const char *filename, const int countRec) {
    FILE *f, *temp;
    Record rec;
    if (!(f = fopen(filename, "rb"))) { perror(filename); return 0; }

    int delRec = read_int("Enter the number of record you want to delete:\n", 1, 100000);
    while (delRec > countRec) {
        printf("Invalid record number. Please try again:\n");
        delRec = read_int("", 1, 100000);
    }

    if (!(temp = fopen("temp.temp", "wb"))) {
        perror("temp.temp"); fclose(f); return 0;
    }
    // write signature to temp
    if (fwrite(SIGNATURE, 1, SIGN_LEN, temp) != SIGN_LEN) {
        perror("write signature"); fclose(f); fclose(temp); remove("temp.temp"); return 0;
    }
    // skip original signature
    if (fseek(f, SIGN_LEN, SEEK_SET) != 0) {
        perror("fseek"); fclose(f); fclose(temp); remove("temp.temp"); return 0;
    }
    int ok = 1;
    for (int i = 0; i < countRec; i++) {
        if (fread(&rec, sizeof(Record), 1, f) != 1) {
            perror("fread");
            ok = 0;
            break;
        }
        if (i != delRec - 1) {
            if (fwrite(&rec, sizeof(Record), 1, temp) != 1) {
                perror("fwrite");
                ok = 0;
                break;
            }
        }
    }
    fclose(f);
    fclose(temp);

    if (!ok) {
        remove("temp.temp");
        return 0;
    }

    if (remove(filename) != 0) {
        perror("remove"); remove("temp.temp"); return 0;
    }
    if (rename("temp.temp", filename) != 0) {
        perror("rename"); remove("temp.temp"); return 0;
    }
    return 1;
}

int sortFile(const char *filename, const int sortOrder, const int sortField, const int countRec) {
    Record *arr = malloc(sizeof(Record) * countRec);
    if (!arr) return 0;

    FILE *f = fopen(filename, "rb");
    if (!f) { perror(filename); free(arr); return 0; }

    if (fseek(f, SIGN_LEN, SEEK_SET) != 0) { perror("fseek");fclose(f); free(arr); return 0; }

    if (fread(arr, sizeof(Record), countRec, f) != countRec) {
        printf("Error: failed to read all records from file\n"); fclose(f); free(arr); return 0;
    }
    fclose(f);

    bubbleSort(arr, countRec, sortField, sortOrder);

    if (!(f = fopen(filename, "rb+")))
        { perror(filename); free(arr); return 0; }

    if (fseek(f, SIGN_LEN, SEEK_SET) != 0) { perror("fseek"), fclose(f); free(arr); return 0; }

    if (fwrite(arr, sizeof(Record), countRec, f) != countRec) {
        perror("fwrite");
        fclose(f); free(arr); return 0;
    }

    fclose(f);
    free(arr);
    return 1;
}

void bubbleSort(Record *arr, const int n, const int sortField, const int sortOrder) {
    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - 1 - i; j++) {
            int c = compareRec(&arr[j], &arr[j+1], sortField);

            int needSwap = (sortOrder == SORT_ASC) ? c > 0 : c < 0;

            if (needSwap) {
                Record tmp = arr[j];
                arr[j] = arr[j+1];
                arr[j+1] = tmp;
            }
        }
    }
}

int compareRec(const Record *a, const Record *b, const int sortField) {
    switch (sortField) {
        case SORT_BY_REGION:
            return strcmp(a->region, b->region);
        case SORT_BY_AREA:
            if (a->area < b->area) return -1;
            if (a->area > b->area) return  1;
            return 0;
        case SORT_BY_POPULATION:
            if (a->population < b->population) return -1;
            if (a->population > b->population) return  1;
            return 0;
        default:
            return 0;
    }
}

int insertSorted(const char *filename, const int lastSortOrder, const int lastSortField) {
    FILE *f = fopen(filename, "rb");
    if (!f) { perror(filename); return 0; }
    if (!checkSignature(f)) { printf("Invalid file format (wrong signature)\n"); fclose(f); return 0; }

    int countRec;
    if (!numOfRecords(filename, &countRec)) return 0;

    Record *arr = malloc(sizeof(Record) * (countRec+1));
    if (!arr) { fclose(f); return 0; }

    if (fseek(f, SIGN_LEN, SEEK_SET) != 0) { perror("fseek");fclose(f); free(arr); return 0; }

    if (fread(arr, sizeof(Record), countRec, f) != countRec) {
        printf("Error: failed to read all records from file\n"); fclose(f); free(arr); return 0;
    }
    fclose(f);
    insertRec(arr, countRec, lastSortOrder, lastSortField);

    if (!(f = fopen(filename, "rb+"))) {
        perror(filename); free(arr); return 0;
    }

    if (fseek(f, SIGN_LEN, SEEK_SET) != 0) { perror("fseek"), fclose(f); free(arr); return 0; }

    if (fwrite(arr, sizeof(Record), countRec+1, f) != countRec+1) {
        perror("fwrite");
        fclose(f); free(arr); return 0;
    }

    fclose(f);
    free(arr);
    return 1;
}

void insertRec(Record *arr, const int n, int lastSortOrder, int lastSortField) {
    Record newRec;
    create_str(newRec.region, 20, "Enter the region: ");
    newRec.area = read_float("Enter the area: ", 0, 100000);
    newRec.population = read_int("Enter the population: ", 0, 100000);

    int pos = n;
    for (int i = 0; i < n; i++) {
        int c = compareRec(&newRec, &arr[i], lastSortField);
        if (lastSortOrder == SORT_ASC && c <= 0 || lastSortOrder == SORT_DESC && c >= 0) {
            pos = i;
            break;
        }
    }

    for (int i = n; i > pos; i--) {
        arr[i] = arr[i-1];
    }
    arr[pos] = newRec;
}

int readFile(const char *filename) {
    Record rec;
    FILE *f = fopen(filename, "rb");
    if (!f) { perror(filename); return 0; }
    if (fseek(f, SIGN_LEN, SEEK_SET) != 0) {
        perror("fseek"); fclose(f); return 0;
    }
  
    int i = 1;
    while (fread(&rec, sizeof(Record), 1 , f) == 1 ) {
        printf("%d) ", i++);
        printf("Region: %s\n", rec.region);
        printf("   Area: %.2f\n", rec.area);
        printf("   Population: %d\n", rec.population);
    }
  
    if (ferror(f)) {perror("fread"); fclose(f); return 0; }
    fclose(f);
    return 1;
}
