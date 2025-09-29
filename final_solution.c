/*
********************************************
DOCUMENTATION
****************************************
remember :

In C: meglio non castare → p = malloc(sizeof *p);

In C++: serve il cast → p = (int*) malloc(sizeof(int)); (anche se si usa new al posto di malloc).
________________________________________________________________________________________________
Exercise: Create a data structure to store people named "Nicola"
who are older than the global population average, but with a salary above
the average + 1 sigma, i.e., outside the normal region by 68.3% probability.

Save this data in:
-- text file "output.txt"
-- CSV file "output.csv"
________________________________________________________________________________________________

Test phases after a long break:

- create a typedef and print it using a custom logging support function
- create a pointer to the structure and access the fields
- now create a data structure that contains multiple people

Run everything with WSL, remembering that in C, on LINUX, it compiles and runs like this:

> gcc test.c -o test
> ./test

*/



// #################
// # Library(s) sec #
// #################

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <unistd.h>
#include <math.h>
#include <ctype.h>



// #################
// # Constants sec #
// #################

#define DIM_NOME 256
#define NUM_TEST 40
char str_header_sep[] = "\n*********************************************************************************\n";
char mem_err[] = "[OS] Failed allocation ...\n";
char new_vec_alert[] = "[OS] Successful allocation ! \n";
int min_age_offset = 20; // minimum age is 20 years
int min_salary_offset = 20000; // minimum salary is 20k



typedef struct Person {
    char name[DIM_NOME];
    int age;
    float salary;
} Person_t;

typedef struct GlobalContainer {
    int num_people;
    Person_t *P_vec;
} GlobalContainer_t;

typedef struct Filter {
    char name[DIM_NOME];
    int age_avg;
    float salary_avg;
    float salary_std;
} Filter_t;





// ---------- Prototypes ----------
Person_t create_person(int id);
GlobalContainer_t* create_person_array(int num_people);
void display_person(Person_t *p);
void display_all_people(GlobalContainer_t *gc);
void filter_rich_people(GlobalContainer_t *gc, const char *txtfile, const char *csvfile);
float avg(float *v, int n);
float std(float *v, int n, float mean);
void to_lowercase(char *s);
int contains_ignore_case(const char *str, const char *substr);
void display_log(char *msg);
void reader();




// ---------- Main ----------
int main() {
    srand(time(NULL));
    GlobalContainer_t *gc = create_person_array(NUM_TEST);
    display_all_people(gc);
    filter_rich_people(gc, "output.txt", "output.csv");

    if (gc) {
        free(gc->P_vec);
        free(gc);
    }
    reader();

    return 0;
}

// ---------- Implementation ----------

// random generation
Person_t create_person(int id) {
    Person_t p;
    if (id % 5 == 0) strcpy(p.name, "Nicola"); // each 5° -> Nicola
    else snprintf(p.name, DIM_NOME, "User%d", id);

    p.age = min_age_offset + rand() % 40; // 20-60 years
    p.salary = min_age_offset + rand() % 80000; // 20k-100k
    return p;
}





GlobalContainer_t* create_person_array(int num_people) {
    GlobalContainer_t *gc = (GlobalContainer_t *) malloc(sizeof(GlobalContainer_t));
    if (!gc) { perror(mem_err); return NULL; }

    gc->num_people = num_people;
    gc->P_vec =  (Person_t*)  malloc(num_people * sizeof(Person_t));

    if (!gc->P_vec) { perror(mem_err); free(gc); return NULL; }

    for (int i = 0; i < num_people; i++) {
        gc->P_vec[i] = create_person(i);
    }

    return gc;
}



void display_person(Person_t *p) {
    printf("Name=%s | Age=%d | Salary=%.2f\n", p->name, p->age, p->salary);
}


void display_all_people(GlobalContainer_t *gc) {
    printf("\n--- All People ---\n");
    for (int i = 0; i < gc->num_people; i++) {
        display_person(&gc->P_vec[i]);
    }
}

float avg(float *v, int n) {
    float sum = 0.0f;
    for (int i = 0; i < n; i++) sum += v[i];
    return sum / n;
}

float std(float *v, int n, float mean) {
    float s = 0.0f;
    for (int i = 0; i < n; i++) s += pow((v[i] - mean),2);
    return sqrt(s / n);
}

void filter_rich_people(GlobalContainer_t *gc, const char *txtfile, const char *csvfile) {
    int n = gc->num_people;
    /* Helper array variables  */
    float *salaries = malloc(n * sizeof(float));
    float *ages = malloc(n * sizeof(float));

    for (int i = 0; i < n; i++) {
        salaries[i] = gc->P_vec[i].salary;
        ages[i] = gc->P_vec[i].age;
    }

    float salary_mean = avg(salaries, n);
    float salary_sigma = std(salaries, n, salary_mean);
    float age_mean = avg(ages, n);

    free(salaries);
    free(ages);

    Filter_t filter;
    strcpy(filter.name, "Nicola");
    filter.age_avg = (int)age_mean;
    filter.salary_avg = salary_mean;
    filter.salary_std = salary_sigma;

    FILE *ftxt = fopen(txtfile, "w");
    FILE *fcsv = fopen(csvfile, "w");
    if (!ftxt || !fcsv) { perror("file open"); return; }

    fprintf(ftxt, "Filter: name=%s, age_avg=%d, salary_avg=%.2f, sigma=%.2f\n\n",
            filter.name, filter.age_avg, filter.salary_avg, filter.salary_std);

    fprintf(fcsv, "Name,Age,Salary\n");

    for (int i = 0; i < n; i++) {
        Person_t *p = &gc->P_vec[i];
        if (contains_ignore_case(p->name, filter.name) &&
            p->age > filter.age_avg &&
            p->salary > filter.salary_avg + filter.salary_std) {
            
            fprintf(ftxt, "Name=%s | Age=%d | Salary=%.2f\n", p->name, p->age, p->salary);
            fprintf(fcsv, "%s,%d,%.2f\n", p->name, p->age, p->salary);
        }
    }

    fclose(ftxt);
    fclose(fcsv);

    display_log("Rich People found and  data saved to 'output.csv'");
    printf("\nFiltered data saved to %s and %s\n", txtfile, csvfile);
}



/* Used to print a log */
/* Used to print a log with a customized format*/
void display_log(char *msg){
    time_t now;
    struct tm  *t_utc;
    char ts_utc[32];

    time(&now);

    //  UTC
    t_utc = gmtime(&now);
    snprintf(ts_utc, sizeof(ts_utc), "[ %02d.%02d.%02d %02d.%02d.%04d UTC ]",
             t_utc->tm_hour+2, t_utc->tm_min, t_utc->tm_sec,
             t_utc->tm_mday, t_utc->tm_mon + 1, t_utc->tm_year + 1900);

    printf("******************************************************************\n");
    printf("%s (UTC)\n", ts_utc);
    printf("Text Log message [from Process %d]  : %s\n", getpid(), msg);
    printf("******************************************************************\n");

}




// lowercase in-place
void to_lowercase(char *s) {
    for (; *s; s++) {
        *s = tolower((unsigned char)*s);
    }
}



int contains_ignore_case(const char *str, const char *substr) {
    char *str_copy = strdup(str);
    char *substr_copy = strdup(substr);

    if (!str_copy || !substr_copy) {
        free(str_copy);
        free(substr_copy);
        return 0; 
    }

    to_lowercase(str_copy);
    to_lowercase(substr_copy);

    int found = strstr(str_copy, substr_copy) != NULL;

    free(str_copy);
    free(substr_copy);

    return found;
}



// optional support function 

void reader(){

    FILE *fp = fopen("output.csv", "r");
    if (!fp) {
        perror("Error opening output.csv");
        return EXIT_FAILURE;
    }

    char line[DIM_NOME];
    int line_num = 0; // counter

    while (fgets(line, sizeof(line), fp)) {
        line_num++;

        // ignore the header
        if (line_num == 1) {
            printf("Header: %s", line);
            continue;
        }

        char name[128];
        int age;
        float salary;

        // sscanf with 3 fields comma separated
        // %127[^,] -> until to 127 chars without comma [REGULAR EXPRESSION]
        if (sscanf(line, "%127[^,],%d,%f", name, &age, &salary) != 3) {
            fprintf(stderr, "Error parsing - Invalid CSV line %d: %s", line_num, line);
            continue;
        }

        printf("OK line %d -> Name=%s | Age=%d | Salary=%.2f\n",
               line_num, name, age, salary);
    }

    fclose(fp);
}