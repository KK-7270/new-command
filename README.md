# errorcopy

errorcopy is a command-line tool that displays text from standard input
and copies it to the Windows clipboard.

## Features

- Reads text from standard input
- Displays the received text
- Copies the text to the Windows clipboard

## Requirements

- GCC
- Ubuntu on WSL
- Windows `clip.exe`

## Build

```bash
gcc -Wall -Wextra -o errorcopy src/errorcopy.c
```

## Usage

```bash
echo "Hello errorcopy" | ./errorcopy
```

You can also copy compiler error messages:

```bash
gcc main.c -o main 2>&1 | ./errorcopy
```

## License

This project is licensed under the MIT License.
