#ifndef METADATA_H
#define METADATA_H

#include <stdio.h>

void view(char *);
void edit(char *,char *,char *);
int fnamevalid(char *);
int validfile(char *);
unsigned int getsize(FILE *,int);
void resize(FILE *,int,int);

#endif