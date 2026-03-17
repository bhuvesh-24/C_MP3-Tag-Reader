#include "mp3.h"

void display_help()
{
    printf("\n=====================================================\n");
    printf("                  MP3 TAG EDITOR - MENU        \n");
    printf("=====================================================\n\n");

    printf(" Usage:\n");
    printf("./a.out -[tTaAycCg] \"value\" <file>\n");
    printf("./a.out -v <file>\n");
    printf("./a.out --help | -h\n\n");

    printf("🎛️  Options:\n");
    printf("-t : Edit Title tag\n");
    printf("-a : Edit Artist tag\n");
    printf("-A : Edit Album tag\n");
    printf("-y : Edit Year tag\n");
    printf("-C : Edit Composer tag\n");
    printf("-c : Edit Content tag (comments)\n");
    printf("-v : View MP3 tags\n");
    printf("-h,--help Show this help menu\n");

    printf("\n====================================================\n");
}