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

### Record 3

- Tool: Codex
- Input requirement: Complete assessment checkpoint 2 by creating a `feature` branch, adding advanced custom functions, improving the system menu, and recording the Git process.
- AI generated result: The C++ program was upgraded from a simple command-line formatter to an interactive menu system. New functions include word counting, custom body font name, body size, fixed line spacing, heading prefix settings, save confirmation, unsupported file type checks, invalid menu option handling, and invalid parameter handling.
- My optimization: Kept command-line mode for automatic testing while adding menu mode for the assessment demonstration. The advanced settings are written into the output as a plain text format header, which is easier to verify in screenshots.

## Checkpoint 2 Summary

The `feature` branch adds advanced document statistics, configurable format options, a complete menu flow, and stronger error handling. After testing, the branch is merged back into `master`.

