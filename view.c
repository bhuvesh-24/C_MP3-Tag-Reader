/* 

--------VIEW Operation--------

- ./a.out -v filename;

1 - Skip 10 bytes of header(3 bytes of sign(ID3) + 2 bytes of version + 1 byte of flag + 4 bytes of size)
2 - Read 4 bytes of tag
3 - Read 4 bytes of size
4 - Convert the size(big endian to little endian)
5 - Skip 3 bytes of flag(2 bytes of flag + 1 byte of '/0')
6 - Read size-1 bytes of tag data

Repeat this procedure 6 times by using for loop.

*/

#include "mp3.h"

void view_tags(const char *filename)
{
    FILE *fp = fopen(filename, "rb");
    if (!fp) {
        printf("File open failed\n");
        return;
    }

    char id[5];
    unsigned char size1[4];int size;
    
    fseek(fp, 10, SEEK_SET); // skip ID3 header

    printf("\n-----------------------------------------------------------\n");printf("\n");
    printf("                 Viewing MP3 Tags for: %s\n", filename);printf("\n");
    printf("\n-----------------------------------------------------------\n");;printf("\n");

    while (fread(id, 1, 4, fp) == 4) 
    {
        id[4] = '\0';
        fread(size1, 4, 1, fp);
         // convert big-endian to little-endian
        // size = ((size1[0] << 24) | (size1[1] << 16) | (size1[2] << 8) | size1[3]);
        size = ((size1[0] << 21) | (size1[1] << 14) | (size1[2] << 7) | size1[3]);

        fseek(fp, 2, SEEK_CUR); // skip 2 bytes of flag value
        char *buffer = malloc(size + 1);//size+1 for '\0'
        if (!buffer) 
        {
            printf("Memory allocation failed\n");
            fclose(fp);
        return;
        }

        if (size <= 0) 
        {
            
            printf("Invalid size!!!\n");
            break;
        }

        fread(buffer, 1, size, fp);//reads 1byte of (size) members from fp and store in buffer
        //read content
        buffer[size] = '\0';

        if (strcmp(id, TITLE) == 0)
            printf("Title: %s\n", buffer + 1);  // skip encoding byte
        else if (strcmp(id, ARTIST) == 0)
            printf("\nArtist: %s\n", buffer + 1);
        else if (strcmp(id, ALBUM) == 0)
            printf("\nAlbum: %s\n", buffer + 1);
        else if (strcmp(id, YEAR) == 0)
            printf("\nYear: %s\n", buffer + 1);
        else if (strcmp(id, COMPOSER) == 0)
            printf("\nComposer: %s\n", buffer + 1);
        else if (strcmp(id, CONTENT) == 0)
            printf("\nTrack: %s\n", buffer + 1);

        free(buffer);
    }
    printf("\n-----------------------------------------------------------\n");printf("\n");
    fclose(fp);
}