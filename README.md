# Library Management System

This is a C++ console application for managing library books, members, and borrowing records. It keeps data in local files so book and member information remains available after closing the program.

## Features

- Add new books
- Add library members
- Issue books to members
- Return issued books
- Search books by title or author
- View borrowing records
- Store records using file handling

## Project Structure

```text
main.cpp
CMakeLists.txt
README.md
.gitignore
```

## Technologies Used

- C++
- Object-oriented programming
- File handling
- Standard Template Library

## Compile

```bash
g++ -std=c++17 main.cpp -o library_management
```

For Windows:

```bash
g++ -std=c++17 -static main.cpp -o library_management.exe
```

## Run

```bash
./library_management
```

For Windows:

```bash
library_management.exe
```

## Data Files

The application creates these files automatically:

```text
books.dat
members.dat
borrow_records.dat
```
