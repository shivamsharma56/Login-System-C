# Login System in C

A simple console-based user registration and login program written in C.

## Features

- Register a new user (up to 10 users)
- Log in with username and password
- Password is hidden with `*` while typing, with Backspace support
- Rejects empty and duplicate usernames
- Handles invalid menu input

## Requirements

- Windows (the program uses `conio.h`)
- GCC compiler, such as MinGW

## How to Run

```bash
gcc login_system.c -o login_system
.\login_system.exe
```

## Menu

```
1. Register
2. Login
3. Exit
```

## Concepts Used

Structures, arrays, functions, strings, loops, `switch`, and character-by-character input with `_getch()`.

## Limitations

- Users are stored in memory, so they are lost when the program closes.
- Passwords are stored as plain text. This is a learning project, not for real-world use.
- Usernames and passwords can be at most 29 characters.

## Future Improvements

- Save users to a file
- Hash passwords
- Add a change password option
- Support Linux and macOS using `termios.h`

## Author

Shivam Sharma
