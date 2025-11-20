#include "archiver.h"
#include "xor_cipher.h"

#include <stdio.h>
#include <stdint.h>
#include <string.h>
#include <stdlib.h>

#define MAGIC "SFA1"
#define FLAG_ENCRYPTED 0x01
#define BUFFER_SIZE 4096


static int write_uint32(FILE *f, uint32_t value)
{
    if (fwrite(&value, sizeof(value), 1, f) != 1) {
        return -1;
    }
    return 0;
}

static int read_uint32(FILE *f, uint32_t *value)
{
    if (fread(value, sizeof(*value), 1, f) != 1) {
        return -1;
    }
    return 0;
}

static int write_uint64(FILE *f, uint64_t value)
{
    if (fwrite(&value, sizeof(value), 1, f) != 1) {
        return -1;
    }
    return 0;
}

static int read_uint64(FILE *f, uint64_t *value)
{
    if (fread(value, sizeof(*value), 1, f) != 1) {
        return -1;
    }
    return 0;
}

/* Створення архіву */

int create_archive(const char *archive_name,
                   char **input_files,
                   int file_count,
                   const char *key)
{
    if (file_count <= 0) {
        fprintf(stderr, "No input files provided.\n");
        return 1;
    }

    FILE *out = fopen(archive_name, "wb");
    if (!out) {
        perror("Cannot open archive for writing");
        return 1;
    }


    uint8_t flags = 0;
    if (key && key[0]) {
        flags |= FLAG_ENCRYPTED;
    }

    if (fwrite(MAGIC, 1, 4, out) != 4 ||
        fwrite(&flags, 1, 1, out) != 1 ||
        write_uint32(out, (uint32_t)file_count) != 0) {
        fprintf(stderr, "Failed to write archive header.\n");
        fclose(out);
        return 1;
    }

    uint8_t buffer[BUFFER_SIZE];

    for (int i = 0; i < file_count; i++) {
        const char *filename = input_files[i];
        FILE *in = fopen(filename, "rb");
        if (!in) {
            perror("Cannot open input file");
            fclose(out);
            return 1;
        }

        if (fseek(in, 0, SEEK_END) != 0) {
            perror("fseek");
            fclose(in);
            fclose(out);
            return 1;
        }
        long file_size_long = ftell(in);
        if (file_size_long < 0) {
            perror("ftell");
            fclose(in);
            fclose(out);
            return 1;
        }
        uint64_t file_size = (uint64_t)file_size_long;
        rewind(in);

        uint32_t name_len = (uint32_t)strlen(filename);

        if (write_uint32(out, name_len) != 0 ||
            fwrite(filename, 1, name_len, out) != name_len ||
            write_uint64(out, file_size) != 0) {
            fprintf(stderr, "Failed to write file header for %s\n", filename);
            fclose(in);
            fclose(out);
            return 1;
        }

        uint64_t remaining = file_size;

        while (remaining > 0) {
            size_t to_read = (remaining > BUFFER_SIZE) ?
                             BUFFER_SIZE : (size_t)remaining;

            size_t read_bytes = fread(buffer, 1, to_read, in);
            if (read_bytes != to_read) {
                fprintf(stderr, "Read error in file %s\n", filename);
                fclose(in);
                fclose(out);
                return 1;
            }

            if (flags & FLAG_ENCRYPTED) {
                xor_buffer(buffer, read_bytes, key);
            }

            if (fwrite(buffer, 1, read_bytes, out) != read_bytes) {
                fprintf(stderr, "Write error to archive.\n");
                fclose(in);
                fclose(out);
                return 1;
            }

            remaining -= read_bytes;
        }

        fclose(in);
        printf("Added: %s (%llu bytes)\n",
               filename,
               (unsigned long long)file_size);
    }

    fclose(out);
    printf("Archive created: %s\n", archive_name);
    return 0;
}


int extract_archive(const char *archive_name,
                    const char *key)
{
    FILE *in = fopen(archive_name, "rb");
    if (!in) {
        perror("Cannot open archive for reading");
        return 1;
    }

    char magic[4];
    if (fread(magic, 1, 4, in) != 4 || memcmp(magic, MAGIC, 4) != 0) {
        fprintf(stderr, "Not a valid archive file.\n");
        fclose(in);
        return 1;
    }

    uint8_t flags = 0;
    if (fread(&flags, 1, 1, in) != 1) {
        fprintf(stderr, "Failed to read flags.\n");
        fclose(in);
        return 1;
    }

    uint32_t file_count = 0;
    if (read_uint32(in, &file_count) != 0) {
        fprintf(stderr, "Failed to read file count.\n");
        fclose(in);
        return 1;
    }

    int encrypted = (flags & FLAG_ENCRYPTED) != 0;
    if (encrypted && (!key || !key[0])) {
        fprintf(stderr, "Archive is encrypted, but no key provided.\n");
        fclose(in);
        return 1;
    }

    uint8_t buffer[BUFFER_SIZE];

    for (uint32_t i = 0; i < file_count; i++) {
        uint32_t name_len = 0;
        if (read_uint32(in, &name_len) != 0 || name_len == 0) {
            fprintf(stderr, "Invalid file name length.\n");
            fclose(in);
            return 1;
        }

        char *filename = (char *)malloc(name_len + 1);
        if (!filename) {
            fprintf(stderr, "Memory allocation failed.\n");
            fclose(in);
            return 1;
        }

        if (fread(filename, 1, name_len, in) != name_len) {
            fprintf(stderr, "Failed to read file name.\n");
            free(filename);
            fclose(in);
            return 1;
        }
        filename[name_len] = '\0';

        uint64_t file_size = 0;
        if (read_uint64(in, &file_size) != 0) {
            fprintf(stderr, "Failed to read file size for %s.\n", filename);
            free(filename);
            fclose(in);
            return 1;
        }

        FILE *out = fopen(filename, "wb");
        if (!out) {
            perror("Cannot create output file");
            free(filename);
            fclose(in);
            return 1;
        }

        uint64_t remaining = file_size;
        while (remaining > 0) {
            size_t to_read = (remaining > BUFFER_SIZE) ?
                             BUFFER_SIZE : (size_t)remaining;

            size_t read_bytes = fread(buffer, 1, to_read, in);
            if (read_bytes != to_read) {
                fprintf(stderr, "Failed to read data for %s.\n", filename);
                free(filename);
                fclose(out);
                fclose(in);
                return 1;
            }

            if (encrypted) {
                xor_buffer(buffer, read_bytes, key);
            }

            if (fwrite(buffer, 1, read_bytes, out) != read_bytes) {
                fprintf(stderr, "Failed to write data to %s.\n", filename);
                free(filename);
                fclose(out);
                fclose(in);
                return 1;
            }

            remaining -= read_bytes;
        }

        fclose(out);
        printf("Extracted: %s (%llu bytes)\n",
               filename,
               (unsigned long long)file_size);
        free(filename);
    }

    fclose(in);
    printf("Archive extracted from: %s\n", archive_name);
    return 0;
}