#include <stdio.h>
#include <string.h>
#include "metadata.h"

void help()
{
    printf("To view the mp3 file details use command : ./a.out -v <filename>\n");
    printf("To edit a tag of mp3 file use command    : ./a.out -e <tag> <new tag content> <filename>\n");
    printf("Available tags are TIT2(title) TPE1(artist) TALB(album) TYER(year) TCON(genre) COMM(comment)\n");
}

int main(int count,char **argv)
{
    if(count==1)
    {
        printf("Try './a.out -h' for help\n");
        return 1;
    }

    if(strcmp(argv[1],"-h")==0 && count==2)
    {
        help();
        return 0;
    }

    if(strcmp(argv[1],"-v")==0)
    {
        if(count!=3)
        {
            printf("Command not found\nDid you mean : ./a.out -v <filename>\n");
            return 1;
        }

        if(!fnamevalid(argv[2]))
        {
            printf("Not a valid mp3 file name\n");
            return 1;
        }

        view(argv[2]);
        return 0;
    }

    if(strcmp(argv[1],"-e")==0)
    {
        if(count!=5)
        {
            printf("Command not found\nDid you mean : ./a.out -e <tag> <new tag content> <filename>\n");
            return 1;
        }

        if(strcmp(argv[2],"TIT2") && strcmp(argv[2],"TPE1") && strcmp(argv[2],"TALB") && strcmp(argv[2],"TYER") && strcmp(argv[2],"TCON") && strcmp(argv[2],"COMM"))
        {
            printf("Not a valid tag\n");
            help();
            return 1;
        }

        if(!fnamevalid(argv[4]))
        {
            printf("Not a valid mp3 file name\n");
            return 1;
        }

        edit(argv[2],argv[3],argv[4]);
        return 0;
    }

    printf("Command not found\nTry './a.out -h' for help\n");
    return 1;
}