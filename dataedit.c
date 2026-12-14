#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include "metadata.h"

void edit(char *tag,char *newcontent,char *filename)
{
    FILE *fp,*tp;
    char tagname[5];
    char tempname[512];
    int size=0,tagsize,pos=0,found=0,i,ch;
    int newlen=strlen(newcontent);
    int newsize,newtagsize;
    long start=0;

    if(strcmp(tag,"TYER")==0)
    {
        if(newlen!=4)
        {
            printf("Year must be exactly 4 digits (example: 2024)\n");
            return;
        }
        for(i=0;i<4;i++)
        {
            if(!isdigit((unsigned char)newcontent[i]))
            {
                printf("Year must be exactly 4 digits (example: 2024)\n");
                return;
            }
        }
    }

    fp=fopen(filename,"rb");
    if(fp==NULL)
    {
        printf("Unable to open file '%s'\n",filename);
        return;
    }

    fseek(fp,6,SEEK_SET);
    tagsize=getsize(fp,1);

    while(pos+10<=tagsize)
    {
        start=ftell(fp);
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

        if(strcmp(tagname,tag)==0)
        {
            found=1;
            break;
        }
        fseek(fp,size,SEEK_CUR);
    }

    if(!found)
    {
        printf("Tag %s not found in this file.\n",tag);
        fclose(fp);
        return;
    }

    newsize=1+newlen;
    if(strcmp(tag,"COMM")==0)
    newsize=newsize+4;
    newtagsize=tagsize-size+newsize;

    sprintf(tempname,"%s.tmp",filename);
    tp=fopen(tempname,"wb");

    rewind(fp);
    for(i=0;i<6;i++)
    putc(getc(fp),tp);
    resize(tp,newtagsize,1);

    fseek(fp,10,SEEK_SET);
    for(i=10;i<start;i++)
    putc(getc(fp),tp);

    fwrite(tag,1,4,tp);
    resize(tp,newsize,2);
    putc(0,tp);
    putc(0,tp);
    putc(0,tp);
    if(strcmp(tag,"COMM")==0)
    {
        fputs("eng",tp);
        putc(0,tp);
    }
    fwrite(newcontent,1,newlen,tp);

    fseek(fp,start+10+size,SEEK_SET);
    while((ch=getc(fp))!=EOF)
    putc(ch,tp);

    fclose(fp);
    fclose(tp);
    rename(tempname,filename);
    printf("Tag %s updated successfully.\n",tag);
}