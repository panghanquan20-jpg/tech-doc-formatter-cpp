# AI Assisted Development Log

## Project Goal

Build a basic C++ tool for technical document formatting and version control practice.

## AI Tool Selection

I used Codex because it can inspect the local Windows environment, run Git commands, write C++ code, compile the program, and keep the implementation aligned with the assessment requirements.

## Development Records

### Record 1

- Tool: Codex
- Input requirement: Build a C++ basic version with file reading, simple formatting, and automatic cleanup of extra spaces and blank lines.
- AI generated result: A C++ command-line program with input and output file parameters, line cleanup functions, heading detection, and output writing.
- My optimization: Kept the feature scope simple so the code is easy to explain during assessment. The functions were split into `trim`, `collapseSpaces`, `looksLikeHeading`, and `formatLines`.

### Record 2

- Tool: Codex
- Input requirement: Prepare Git assessment materials and keep an AI development log in the project folder.
- AI generated result: README, sample input, C++ source file, and this AI assisted development log.
- My optimization: The project uses plain C++17 and simple PowerShell commands so it can run on a common Windows development environment.

## Current Version Summary

The first version can read a text file, clean line-level redundant spaces, remove repeated blank lines, and write the formatted result to a new file.

