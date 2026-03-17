#include "mp3.h"

int main(int argc, char *argv[])
{
    if (argc < 2) {
        printf("\n-----------------------------------------------------------\n");
        printf("ERROR: Missing arguments!\n\n");
        printf("Usage:\n");
        printf("./a.out --help | ./a.out -h \n");
        printf("./a.out -v <filename>\n");
        printf("./a.out -e -t/-a/-A/-y/-c/-T/-g <new_value> <filename>\n");
        printf("\n-----------------------------------------------------------\n");
        return 1;
    }

    if ((strcmp(argv[1], "--help") == 0) || strcmp(argv[1],"-h")==0) {
        display_help();
    }
    else if (strcmp(argv[1], "-v") == 0) {
        if (argc < 3) {
            printf("\nOops! No MP3 file provided to view tags.\n");
            printf("Try again with: ./a.out -v <filename>\n");
            return 1;
        }
        
        view_tags(argv[2]);
    }
    else if (strcmp(argv[1], "-e") == 0) {
        {
            printf("\n---------------------------------------------------------\n");printf("\n");
            printf("                        EDITING MODE \n");
            printf("\n---------------------------------------------------------\n");printf("\n");
        }
        if (argc < 5) {
            printf("\nMissing arguments!\n");
            printf("\nPlease pass tag arguments which you want to edit\neg:./a.out -e -t/-a/-A/-C/-c/-y mp3filename\n");
            return 1;
        }
        char *option = argv[2];  
        char *value = argv[3];
        char *filename = argv[4];

        if (strcmp(option, "-t") == 0){
            printf("\nEditing -> Title Tag...\n");
            edit_tag(filename, TITLE, value);}
        else if (strcmp(option, "-a") == 0){
            printf("\nEditing -> Artist Tag...\n");
            edit_tag(filename, ARTIST, value);}
        else if (strcmp(option, "-A") == 0){
            printf("\nEditing -> Album Tag...\n");
            edit_tag(filename, ALBUM, value);}
        else if (strcmp(option, "-y") == 0){
            printf("\nEditing -> Year Tag...\n");
            edit_tag(filename, YEAR, value);}
        else if (strcmp(option, "-C") == 0){
            printf("\nEditing -> Composer Tag...\n");
            edit_tag(filename, COMPOSER, value);}
        else if (strcmp(option, "-c") == 0){
            printf("\nEditing -> Content Tag...\n");
            edit_tag(filename, CONTENT, value);}
        else
            printf("Invalid option! Use --help for guidance.\n");
    }
    else {
        printf("\nUnknown command!\n");
        printf("Use --help to see available options.\n");
    }

    return 0;
}
