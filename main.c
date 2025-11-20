#include "archiver.h"

#include <stdio.h>
#include <string.h>


static void print_usage(const char *prog)
{
    printf("Usage:\n");
    printf("  Create : %s -c <archive> [-k key] <files...>\n", prog);
    printf("  Extract: %s -x <archive> [-k key]\n", prog);
}

int main(int argc, char *argv[])
{
    if (argc < 3) {
        print_usage(argv[0]);
        return 1;
    }

    const char *archive_name = NULL;
    const char *key = NULL;
    int mode_create = 0;
    int mode_extract = 0;

    int i = 1;
    while (i < argc) {
        if (strcmp(argv[i], "-c") == 0 && i + 1 < argc) {
            mode_create = 1;
            archive_name = argv[i + 1];
            i += 2;
        } else if (strcmp(argv[i], "-x") == 0 && i + 1 < argc) {
            mode_extract = 1;
            archive_name = argv[i + 1];
            i += 2;
        } else if (strcmp(argv[i], "-k") == 0 && i + 1 < argc) {
            key = argv[i + 1];
            i += 2;
        } else {
            break; 
        }
    }

    if (!archive_name || (mode_create == mode_extract)) {
        print_usage(argv[0]);
        return 1;
    }

    if (mode_create) {
        int file_count = argc - i;
        if (file_count <= 0) {
            fprintf(stderr, "No files specified for archive.\n");
            return 1;
        }
        return create_archive(archive_name, &argv[i], file_count, key);
    } else {
        return extract_archive(archive_name, key);
    }
}