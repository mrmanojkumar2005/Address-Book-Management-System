# Address Book Management System using C

A menu-driven console application to manage contacts, written in C. Contacts are stored in a CSV file, so they are still there the next time you run the program.

## Features

- **Create** a contact with name, phone number and email
- **Search** by name, phone or email (partial matches work, case-sensitive)
- **Edit** a contact's name, phone or email
- **Delete** a contact
- **List** all contacts in a table
- **Save and load** contacts using `contacts.csv`

## Input validation

| Field | Rules |
|-------|-------|
| Name  | At least 3 characters, no digits or punctuation |
| Phone | Exactly 10 digits, starts with 6, 7, 8 or 9, must be unique |
| Email | No capital letters, contains `@`, ends with `.com` |

When creating a contact, you get 3 attempts for each field.

## Concepts used

- Structures and arrays of structures
- Pointers and passing structures by reference
- File handling (`fopen`, `fscanf`, `fprintf`)
- String functions (`strcpy`, `strcmp`, `strstr`, `strlen`)
- Modular programming with multiple source and header files

## Project structure

| File | Purpose |
|------|---------|
| `main.c` | Menu and program entry point |
| `contact.c` / `contact.h` | Contact operations, validation and data types |
| `file.c` / `file.h` | Saving and loading contacts |
| `populate.c` / `populate.h` | Dummy data for testing |
| `contacts.csv` | Stored contacts |

## How to build and run

You need GCC installed.

```bash
git clone https://github.com/<your-username>/<repository-name>.git
cd <repository-name>
gcc main.c contact.c file.c populate.c -o addressbook
./addressbook
```

## Menu

```text
Address Book Menu:
1. Create contact
2. Search contact
3. Edit contact
4. Delete contact
5. List all contacts
6. Exit
```

Choose **6. Exit** to save your changes.

## Future improvements

- Check for duplicate email addresses
- Sort the list by name, phone or email
- Case-insensitive search






