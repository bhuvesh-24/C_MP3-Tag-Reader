#include "mp3.h"

void edit_tag(const char *filename, const char *frameID, const char *newValue)
{
    FILE *fp = fopen(filename, "rb");
    if (!fp) {
        printf("Failed to open file:\n");
        return;
    }

    FILE *temp = fopen("temp.mp3", "wb");
    if (!temp) {
        printf("Temp file creation failed!\n");
        fclose(fp);
        return;
    }

    char id[5];
    unsigned char size1[4];
    unsigned int size;
    

    // Copy ID3 header (10 bytes)
    char header[10];
    fread(header, 1, 10, fp);
    fwrite(header, 1, 10, temp);

    while (fread(id, 1, 4, fp) == 4)
    {
        id[4] = '\0';

        // Read frame size (big endian, not synchsafe for ID3v2.3)
        if (fread(size1, 1, 4, fp) != 4) break;
        size = (size1[0] << 24) | (size1[1] << 16) | (size1[2] << 8) | size1[3];

        // If size is invalid (like 0), stop loop
        if (size == 0) break;

        char flags[2];
        if (fread(flags, 1, 2, fp) != 2) break;

        char *buffer = malloc(size);
        if (!buffer) break;
        if (fread(buffer, 1, size, fp) != size) {
            free(buffer);
            break;
        }

        if (strcmp(id, frameID) == 0)
        {
            int newSize = strlen(newValue) + 1;
            unsigned char newSizeBytes[4] = {
                (newSize >> 24) & 0xFF, 
                (newSize >> 16) & 0xFF,
                (newSize >> 8) & 0xFF, 
                newSize & 0xFF
            };

            fwrite(id, 1, 4, temp);
            fwrite(newSizeBytes, 1, 4, temp);
            fwrite(flags, 1, 2, temp);
            fputc(0x00, temp);
            fwrite(newValue, 1, strlen(newValue), temp);
            printf("\n=====================================================\n");printf("\n");
            printf("              Tag '%s' updated successfully! \n", frameID);
            printf("\n=====================================================\n");printf("\n");

            free(buffer);
            break;   // Stop after updating
        }
        else {
            fwrite(id, 1, 4, temp);
            fwrite(size1, 1, 4, temp);
            fwrite(flags, 1, 2, temp);
            fwrite(buffer, 1, size, temp);
        }

        free(buffer);
    }

   unsigned char data;
while (fread(&data, 1, 1, fp) > 0) {
    fwrite(&data, 1, 1, temp);
}


    fclose(fp);
    fclose(temp);

    remove(filename);
    rename("temp.mp3", filename);
}

