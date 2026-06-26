# Technical Document Formatter

This is a basic C++ command-line tool for formatting technical text documents.

## Features

- Reads text content from an input file.
- Removes leading and trailing spaces from each line.
- Collapses repeated spaces and tabs into one space.
- Removes repeated blank lines.
- Adds a blank line before simple headings.
- Writes the formatted result to an output file.
- Provides an interactive text menu.
- Handles invalid paths, unsupported file types, invalid menu options, and invalid format parameters.
- Supports advanced word counting and custom format settings.

## Build

```powershell
g++ -std=c++17 -Wall -Wextra -O2 src\main.cpp -o doc_formatter.exe
```

## Run

```powershell
.\doc_formatter.exe samples\input.txt samples\output.txt
```

Or start the interactive menu:

```powershell
.\doc_formatter.exe
```
