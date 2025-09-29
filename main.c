/*
****************************************
        DOCUMENTATION
****************************************       

Nel C è possibile operare su file solamente in termini di sequenze
 di byte: stream
 Non esistono funzioni di alto livello come in altri linguaggi
 Usiamo i puntatori. File di testo e file binari.

 Questo significa che un CSV è da parserizzare a dovere ossia se hai la funzione:
// CSV save
    save_geometry_csv(&u_v_plane, "geometry_plane.csv");

allora questa dovrà necessariamente 

void save_geometry_csv(geometry_plane *g, const char *filename) {
    FILE *fp = fopen(filename, "w");
    if (!fp) {
        perror("File open failed");
        return;
    }

    fprintf(fp, "Vector,Component 1,Component 2,Component 3,Modulo\n");
    fprintf(fp, "u,%.2f,%.2f,%.2f,%.2f\n", g->vec1.v[0], g->vec1.v[1], g->vec1.v[2], g->vec1.id);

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


################## 
Osservazioni con questo script e questo INPUT:

Inserisci il nome:
Lombardi Nicola
Inserisci l' eta':  (vuoto perché si arresta prima)
Inserisci il salario: (vuoto perché si arresta prima)


E' ciò che mi permette di fare il programma con il seguente output:
Name = Lombardi Age = 39229856 Salary = 0.00

==> chiaramente non è stata presa tutta la stringa, pur avendo una dimensione di 256 come
    da definizione della typedef
==> age e salary risultano settati a 0 e infinito

Perché? Il problema è lo spazio bianco in Lombardi Nicola



 */


// #################
// # Library(s) sec #
// #################
#include <stdio.h>
#include <stdlib.h>


// #################
// # Constants sec #
// #################
#define DIM_NOME 256

// ########################
// # Glob. variable(s) sec#
// ########################
char str_header_sep[] = "\n*********************************************************************************\n";
char mem_err[] = "[OS] Allocazione fallita...\n";
char new_vec_alert[] = "[OS] Allocazione riuscita ! \n";
char buffer[DIM_NOME]; // used to print and avoid for cycle with snprintf
float precision_angle = 1e-6; // 1 / 10^6
float angle_pi_deg = 180.0;

/*
Example of use "buffer" with snprintf:

snprintf(buffer, sizeof(buffer), 
        "Mutual angle θ = %.2f radians (%.2f degrees)", angle_rad, angle_deg);
This is an automatic concatenation as in Python with the print(f' {string or value} ')

*/


// #################
// # Typedef(s) sec#
// #################
typedef struct Person{
    char name[DIM_NOME];
    int age;
    float salary;
} Person_t;

// #################
// # Prototypes    #
// #################

// Main functions
void display_log(char *msg);


// #################
// # Main Program  #
// #################
int main() {
    Person_t p1;
    Person_t *p1_ptr;
    p1_ptr = &p1;


    FILE *fptr; // used to reach the file output.txt
    /* open for writing */
    fptr = fopen("output.txt", "w");
    if (fptr == NULL)
    {
        printf("File does not exist.\n");
        return;
    }

    display_log("TEST - Creazione di una struttura e scrittura di essa su un file txt");

    printf("Inserisci il nome:\n");
    scanf("%s", p1_ptr->name);
    fprintf(fptr, "Name  = %s\n", p1_ptr->name);

    printf("Inserisci l' eta':\n");
    scanf("%d", &p1_ptr->age);
    fprintf(fptr, "Age  = %d\n", p1_ptr->age);

    printf("Inserisci il salario:\n");
    scanf("%f", &p1_ptr->salary);
    fprintf(fptr, "Salary  = %.2f\n", p1_ptr->salary);

    fclose(fptr);
    return 0;
    // return EXIT_SUCCESS;
}



// #################
// # Declarations  #
// #################

/* Used to print a log */
void display_log(char *msg){
    printf("%s%s%s", str_header_sep, msg, str_header_sep);
}