#include <stdio.h>
#include <string.h>
#include "metadata.h"

void view(char *filename)
{
    FILE *fp=fopen(filename,"rb");
    char tagname[5];
    char str[100];
    char title[100]="--",artist[100]="--",album[100]="--";
    char year[100]="--",genre[100]="--",comment[100]="--";
    int size,pos=0,i,n,ch,tagsize,started;

    if(fp==NULL)
    {
        printf("File '%s' does not exist\n",filename);
        return;
    }

    fseek(fp,6,SEEK_SET);
    tagsize=getsize(fp,1);

    while(pos+10<=tagsize)
    {
        if(fread(tagname,1,4,fp)!=4)
            break;
        tagname[4]='\0';
        if(tagname[0]==0)
            break;

        size=getsize(fp,2);
        fseek(fp,2,SEEK_CUR);
        if(size<0 || pos+10+size>tagsize)
            break;
        pos=pos+10+size;

        if(strcmp(tagname,"TIT2") && strcmp(tagname,"TPE1") && strcmp(tagname,"TALB") &&
           strcmp(tagname,"TYER") && strcmp(tagname,"TCON") && strcmp(tagname,"COMM"))
        {
            fseek(fp,size,SEEK_CUR);
            continue;
        }

        n=0;
        started=strcmp(tagname,"COMM");
        for(i=0;i<size;i++)
        {
            ch=getc(fp);
            if(i==0)
                continue;
            if(strcmp(tagname,"COMM")==0 && i<4)
                continue;
            if(started==0)
            {
                if(ch==0)
                    started=1;
                continue;
            }
            if(ch>31 && ch<127 && n<99)
                str[n++]=ch;
        }
        str[n]='\0';

        if(strcmp(tagname,"TIT2")==0)
            strcpy(title,str);
        else if(strcmp(tagname,"TPE1")==0)
            strcpy(artist,str);
        else if(strcmp(tagname,"TALB")==0)
            strcpy(album,str);
        else if(strcmp(tagname,"TYER")==0)
            strcpy(year,str);
        else if(strcmp(tagname,"TCON")==0)
            strcpy(genre,str);
        else
            strcpy(comment,str);
    }
    fclose(fp);

    printf("File    : %s\n",filename);
    printf("Title   : %s\n",title);
    printf("Artist  : %s\n",artist);
    printf("Album   : %s\n",album);
    printf("Year    : %s\n",year);
    printf("Genre   : %s\n",genre);
    printf("Comment : %s\n",comment);
}