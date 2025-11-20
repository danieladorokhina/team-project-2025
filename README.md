# Secure File Archiver

## Team Members
- Daniela Dorokhina

## Project Name
**Secure File Archiver**

## Short Description
This project is a simple archiver tool written in C.  
It allows users to combine multiple files into one archive with optional XOR-based encryption.  
The main goal is to demonstrate knowledge of system programming, file operations, and basic cryptography.

## Repository Info
- Programming language: C  
- Build system: Makefile  
- External libraries: (optional: OpenSSL, or just simple XOR without extra libs)  

## How to run
- Create archive: ./archiver -c archive.arc file1 file2 file3
- Create encrypted archive: ./archiver -c archive.arc -k KEY file1 file2
- Extract archive: ./archiver -x archive.arc

## Project Structure
- "main.c" — argument parsing, entry point  
- "archiver.c/.h" — create & extract archive  
- "xor_cipher.c/.h" — simple XOR encryption  
- "Makefile" — build instructions  

## Archive Format 
- file count  
- for each file: name length, name, size, content  
- if encrypted -> content is XOR-encoded  

## ASCII table
+--------------+---------------------------------------------+
| File         | Purpose                                     |
+--------------+---------------------------------------------+
| main.c       | CLI parser, main function                   |
| archiver.c   | Create/Extract archive logic                |
| archiver.h   | Archive structures & API                    |
| xor_cipher.c | XOR encryption implementation               |
| xor_cipher.h | XOR function declarations                   |
+--------------+---------------------------------------------+
