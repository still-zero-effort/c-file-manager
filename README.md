# C File Manager

A simple console CRUD application in pure C for managing structured data in binary files. 

## Features
* **Custom Security:** Validates binary files using a custom signature (`MY FILE KP9`).
* **CRUD Operations:** Create, read, update, and delete individual records.
* **Sorting:** Built-in bubble sort to order records by region, area, or population (ascending/descending).
* **Zero Dependencies:** Written in standard C, compiled easily on any system.

## How to Compile and Run

You can compile the project using GCC:
`gcc main.c -o file_manager`

Run the compiled executable:
* On Windows: `file_manager.exe`
* On Linux/macOS: `./file_manager`

## Usage
Upon running, the program provides an interactive menu where you can create a new database file or open an existing `.myf` file to manage your records.
