/*
****************************************
        DOCUMENTATION
****************************************    

_________________________________________________________________________________________________
 Esercizio: creare una struttura dati per memorizzare le persone che hanno nome "Nicola"
 e che hanno una età superiore alla media della popolazione globale, ma con un salario sopra
 la media + 1*sigma, ossia fuori dalla regione normale del 68.3 % di probabilità.
 
 Salvare tali dati in:
 -- file di testo "output.txt"
 -- file csv "output.csv"
_________________________________________________________________________________________________


Test phases dopo periodo lungo di break:

- crea una typedef e gestiscila printando usando una funzione di support logging customizzata da te
- crea un puntatore alla struttura e accedi ai campi
- crea adesso una struttura dati che contenga più persone

Esegui il tutto con WSL ricordandoti che in C, su LINUX, si compila ed esegue così:

>  gcc test.c -o test
>  ./test





Bug fixing:
Person_t p, *ptr;
ptr = &p;
...
return ptr; // <<-- ritorni puntatore a variabile locale (p) che sarà invalidata alla return


Person_t *p = create_person();
gc_ptr->P_vec[i] = *p; // copia ok
free(p);               // ERRORE: free su puntatore che punta a stack -> UB



*/


// #################
// # Library(s) sec #
// #################
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <unistd.h> // for getpid()
#include <math.h>


// #################
// # Constants sec #
// #################
#define DIM_NOME 256

// ########################
// # Glob. variable(s) sec#
// ########################
char str_header_sep[] = "\n*********************************************************************************\n";
char mem_err[] = "[OS] Failed allocation ...\n";
char new_vec_alert[] = "[OS] Successful allocation ! \n";
char buffer[DIM_NOME]; // used to print and avoid for cycle with snprintf
float precision_angle = 1e-6; // 1 / 10^6
float angle_pi_deg = 180.0;

/* Documentation: scope of this variables

Example of use "buffer" with snprintf:

snprintf(buffer, sizeof(buffer), 
        "Mutual angle θ = %.2f radians (%.2f degrees)", angle_rad, angle_deg);
This is an automatic concatenation as in Python with the print(f' {string or value} ')

*/







// #################
// # Typedef(s) sec#
// #################


/* The container to filter.
Initially it stores all person. According to the chosen name, it keeps only the correct name
and compute average age and salary > salary_avg + salary_std */
typedef struct GlobalContainer{
    int num_people;
    struct Person *P_vec; // pointer to an array of Person structures
    // P_vec = (Person_t *) malloc(num_people * sizeof(Person_t));
    // P_vec = [p1, p2, p3, ..., pN]

    // hint : Quindi P_vec deve puntare a un array di persone, allocato a parte.
} GlobalContainer_t;




typedef struct Person{
    char name[DIM_NOME];
    int age;
    float salary;
} Person_t;



typedef struct Filter{
    char name[DIM_NOME];
    int age_avg;
    float salary_avg;
    float salary_std;
} Filter_t;
/* Filter_t custom_filter = {"nicola\0", 0, 0.0, 0.0}            */  


// #################
// # Prototypes    #
// #################

// Main functions: builders
Person_t* create_person();
GlobalContainer_t* create_person_array(int num_people);

// support functions
void display_log(char *msg);
void append_data(Person_t *p, const char *filename);
void test_person();
void filter_rich_people(GlobalContainer_t *gc, const char *filename);
void display_csv(const char *filename);
void display_person(Person_t *p);
void display_all_people(GlobalContainer_t *gc);


// #################
// # Main Program  #
// #################
int main() {
    
    display_log("Start of the program");
    GlobalContainer_t *gc = create_person_array(3);

    // test for append data
    if (gc && gc->num_people > 0) {
        append_data(&gc->P_vec[0], "output.csv");
    }

    /* free memory */
    if (gc) {
        if (gc->P_vec) free(gc->P_vec);
        free(gc);
    }

    return 0;
    // return EXIT_SUCCESS;
}



// #################
// # Declarations  #
// #################


/*Documentation: 


For text fields (first name, last name, etc.), it's essential to remove \n, otherwise it will remain inside the string and break the comparison or printout.

For numeric fields (age, salary), it's not strictly necessary to remove it because atoi/atof ignore it.

However, it's good practice to clean up the input anyway (for consistency and for any other parsing functions that aren't as tolerant).

fgets() does not remove \n as default but : atoi and atof YES

atoi("123\n") // returns 123
atoi("123abc") // returns 123
atoi("\n456") // returns 0, because the first character is neither a digit nor a space
atof("12.34\n") // returns 12.34

*/
Person_t* create_person(){
    Person_t p, *ptr;
    ptr = &p;

    if (ptr == NULL) {
        perror("Failed allocation in create_person");
        return NULL;
    }

    printf("Insert the name:\n");
    fgets(ptr->name, DIM_NOME, stdin);
    ptr->name[strcspn(ptr->name, "\n")] = '\0';  // replace newline with null character (endstring)

    printf("Insert the age:\n");
    if (fgets(buffer, DIM_NOME, stdin) != NULL) ptr->age = atoi(buffer);
    else ptr->age = 0;

    printf("Insert the salary:\n");
    if (fgets(buffer, DIM_NOME, stdin) != NULL) ptr->salary = atof(buffer);
    else ptr->salary = 0.0f;
    
    // easy test
    display_person(ptr);
    return ptr;
}


GlobalContainer_t* create_person_array(int num_people){
    GlobalContainer_t *gc_ptr;
    // because it is a pointer, we need to allocate memory for it
    // but the container is only one, so sizeof(GlobalContainer_t)
    gc_ptr = (GlobalContainer_t*)  malloc(1 * sizeof(GlobalContainer_t));
    int i;
    
    if (gc_ptr == NULL) {
        perror(mem_err);
        return NULL;
    }

    gc_ptr->num_people = num_people;
    gc_ptr->P_vec = (Person_t*) malloc(num_people * sizeof(Person_t));

    if (gc_ptr->P_vec == NULL) {
        perror(mem_err);
        free(gc_ptr);
        return NULL;
    }
    
    display_log(new_vec_alert);
    printf("A new test is starting with %d people", num_people);
     
    for (i = 0; i < num_people; i++) {
        printf("\n ---- Person %d ---- \n", i+1);
        Person_t *p = create_person();
        if (p == NULL) {
            /* in case of error, default values */
            gc_ptr->P_vec[i].name[0] = '\0';
            gc_ptr->P_vec[i].age = 0;
            gc_ptr->P_vec[i].salary = 0.0f;
        } else {
            gc_ptr->P_vec[i] = *p; // save the content
            free(p);               // free 
        }
    }
    // end for

    // test the display of all people
    display_all_people(gc_ptr); 

   
    return gc_ptr;
}



void display_all_people(GlobalContainer_t *gc){
    int i;
    printf("\nDisplaying all people in the container:\n");
    for (i = 0; i < gc->num_people; i++) {
        printf("\n ---- Person %d ---- \n", i+1);
        display_person(&gc->P_vec[i]);
    }
}


void display_person(Person_t *p){
    printf("Name  = %s\n", p->name);
    printf("Age  = %d\n", p->age);
    printf("Salary  = %.2f\n", p->salary);
}



/* Used to print a log */
/* Used to print a log with a customized format*/
void display_log(char *msg){
    time_t now;
    struct tm *t_local, *t_utc;
    char ts_local[32], ts_utc[32];

    time(&now);

    // local
    t_local = localtime(&now);
    snprintf(ts_local, sizeof(ts_local), "[ %02d.%02d.%02d %02d.%02d.%04d ]",
             t_local->tm_hour+2, t_local->tm_min, t_local->tm_sec,
             t_local->tm_mday, t_local->tm_mon + 1, t_local->tm_year + 1900);

    //  UTC
    t_utc = gmtime(&now);
    snprintf(ts_utc, sizeof(ts_utc), "[ %02d.%02d.%02d %02d.%02d.%04d UTC ]",
             t_utc->tm_hour+2, t_utc->tm_min, t_utc->tm_sec,
             t_utc->tm_mday, t_utc->tm_mon + 1, t_utc->tm_year + 1900);

    printf("******************************************************************\n");
    printf("%s (local)\n", ts_local);
    printf("%s (UTC)\n", ts_utc);
    printf("Text Log message [from Process %d]  : %s\n", getpid(), msg);
    printf("******************************************************************\n");

}


void append_data(Person_t *p, const char *filename){
    
    /*
    char name[DIM_NOME];
    int age;
    float salary;
    */
    
    if (!p || !filename) return;
    FILE *fp = fopen(filename, "a"); /* append mode */
    if (!fp){
        perror("File open failed during append data");
        return;
    }
    fprintf(fp, "Name,Age,Salary\n");
    fprintf(fp, "%s,%d,%.2f\n", p->name, p->age, p->salary);
    fclose(fp);
    display_log("Rich People plane found and  data saved to 'riches.csv'");
}


void test_person(){
    Person_t p1;
    Person_t *p1_ptr;
    p1_ptr = &p1;

    FILE *fptr; // used to reach the file output.txt
    /* open for writing */
    fptr = fopen("output.txt", "w");
    if (fptr == NULL){
        perror("File does not exist.\n");
        return;
    }

    display_log("TEST - creation of 1 single person and its writing in a TXT file");

    // fill phase ---------------------------------------------
    printf("Insert the name:\n");
    fgets(p1_ptr->name, DIM_NOME, stdin);
    p1_ptr->name[strcspn(p1_ptr->name, "\n")] = '\0';  // togli newline

    printf("Insert the age:\n");
    fgets(buffer, DIM_NOME, stdin);
    p1_ptr->age = atoi(buffer);

    printf("Insert the salary:\n");
    fgets(buffer, DIM_NOME, stdin);
    p1_ptr->salary = atof(buffer);



    // printout ---------------------------------------------
    fprintf(fptr, "Name  = %s\n", p1_ptr->name);
    fprintf(fptr, "Age  = %d\n", p1_ptr->age);
    fprintf(fptr, "Salary  = %.2f\n", p1_ptr->salary);
    fclose(fptr);
    
}
