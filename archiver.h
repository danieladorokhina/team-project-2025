#ifndef ARCHIVER_H
#define ARCHIVER_H

#include <stddef.h>

int create_archive(const char *archive_name,
                   char **input_files,
                   int file_count,
                   const char *key);    

int extract_archive(const char *archive_name,
                    const char *key);    
#endif