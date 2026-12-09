Book Catalog

A small command-line program in C++ to register books (author, title and publication date), save them to a text file and list them later.

Features
Register as many books as you want in one session
Date validation (including leap years); accepts 25 12 2020 or 25/12/2020
Empty fields and invalid answers are rejected and asked again
Catalog is saved to catalog.txt and loaded automatically on the next run
Corrupted records in the file are skipped with a warning
Concepts used
Classes and encapsulation (Book)
struct with validation logic (Date)
File input/output with ifstream and ofstream
std::vector, std::string, string streams and <algorithm>
Build and run
bash
g++ -std=c++17 -Wall -Wextra main.cpp -o catalog
./catalog
Example
Books loaded from the file: 0

Do you want to register new books? (y/n): y

--- Book registration ---
Author name: Machado de Assis
Book title: Dom Casmurro
Publication date (day month year): 01/01/1899
Register another book? (y/n): n
Catalog saved in "catalog.txt" (1 book(s)).

Book #1
Author: Machado de Assis
Title:  Dom Casmurro
Date:   01/01/1899
