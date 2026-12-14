#include <stdio.h>
#include <string.h>
#include "metadata.h"

int fnamevalid(char *fname)
{
    int len=strlen(fname);
    if(len<5 || strcmp(fname+len-4,".mp3")!=0)
    return 0;
    return 1;
}

int validfile(char *mp3file)
{
    unsigned char head[10];
    FILE *fp=fopen(mp3file,"rb");

    if(fp==NULL)
    {
        printf("File '%s' does not exist\n",mp3file);
        return 0;
    }
    if(fread(head,1,10,fp)!=10)
    {
        printf("File is too small\n");
        fclose(fp);
        return 0;
    }
    fclose(fp);

    if(strncmp((char *)head,"ID3",3)!=0 || head[3]!=3 || head[4]!=0)
    {
        printf("Only ID3v2.3.0 is supported\n");
        return 0;
    }
    
    return 1;
}

unsigned int getsize(FILE *fp,int flag)
{
    unsigned int a=getc(fp);
    unsigned int b=getc(fp);
    unsigned int c=getc(fp);
    unsigned int d=getc(fp);

    if(flag==1)
    return ((a&0x7F)<<21) | ((b&0x7F)<<14) | ((c&0x7F)<<7) | (d&0x7F);
    else
    return (a<<24) | (b<<16) | (c<<8) | d;
}

void resize(FILE *fp,int size,int flag)
{
    if(flag==1)
    {
        putc((size>>21)&0x7F,fp);
        putc((size>>14)&0x7F,fp);
        putc((size>>7)&0x7F,fp);
        putc(size&0x7F,fp);
    }
    else
    {
        putc((size>>24)&0xFF,fp);
        putc((size>>16)&0xFF,fp);
        putc((size>>8)&0xFF,fp);
        putc(size&0xFF,fp);
    }
}