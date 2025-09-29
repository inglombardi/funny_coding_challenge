# C vs. Python – Data Filtering Exercise: EXTRACT TRANSFORM LOAD
## Exercise Description

This project compares approaches in C language vs. Python language for solving the same computational problem.

-Task:

Create a data structure to store only the people whose name contains "Nicola".
From that population, select individuals who are:
Older than the global population average age.
Earning a salary above the global average + 1 sigma (i.e., outside the normal region by 68.3% probability).

-Output:

Save results to:
A plain text file: output.txt
A CSV file: output.csv

After generating the CSV, a separate reader() validates the file line by line using a regular expression check (via sscanf) to ensure correctness.

Design principle:

Follow the Single Responsibility Principle (SRP): each function should do one well-defined task.

Ensure proper logging and clean printout.

# Implementation Steps

### main.c

Designed the Person structure.

Experimented with buffering issues.

Chose fgets() instead of fscanf() for safer input handling.

### main5.c

Near-complete version.

Introduced pointer usage for educational purposes.

Concluded that only gc_ptr (pointer to the global container) is justified, while P_vec can be safely managed via index access.

### final_solution.c

Final, functional version.

Implements:

Dynamic array allocation (malloc).

Substring matching (case-insensitive) to detect "Nicola".

Filtering based on average and sigma.

Proper file output to .txt and .csv.

Validation with a CSV reader using sscanf().

# Code Optimization

Throughout the process, optimization was applied step by step using C macros to improve clarity and maintainability:

Constants such as minimum age and salary offsets were defined as macros (#define).

Buffer dimensions and test population size are configurable via macros.

Logging output was centralized into helper functions for consistent formatting.

Usage
Compilation

Run under Linux/WSL:

gcc final_solution.c -o final_solution -lm
./final_solution

## Expected Output

Console: prints all generated people and filtered results.

Files:

output.txt → formatted log of the filtered people.

output.csv → structured data (Name,Age,Salary).

Validation

Run the CSV reader to validate the output file:

gcc csv_reader.c -o csv_reader
./csv_reader


It will print each valid line, or report parsing errors if the CSV format is incorrect.

# Notes

C code emphasizes manual memory management (malloc/free).

Python equivalent would achieve the same result with higher-level abstractions (lists, regex, pandas for CSV).

This comparison highlights the differences between low-level control in C vs. developer productivity in Python in a simple ETL Problem.
