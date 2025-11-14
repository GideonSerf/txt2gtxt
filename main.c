#define __STDC_WANT_LIB_EXT1__ 1
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <errno.h>
#include <stdbool.h>
#include "libgtxt.h"


int main(int argc, char *argv[])
{
  if (argc == 1)
  {
    printf("Please give an input file\n");
    return 1;
  }

  char *inFilePath = argv[1];
  char outFilePath[256];
  bool outFileChosen = false;
  bool reverse = false;
// =====PARSE ARGS=====
{
  if (argc > 2)
  {
    reverse = (!strcmp(argv[2],"reverse"))||(!(strcmp(argv[2],"r")));
    if(!reverse)
    {
      errno_t err = strncpy_s(outFilePath, 256, argv[2], 255);
      outFileChosen = true;
      if (err)
      {
        printf("Error in copying out file path: %d\n", err);
        return 1;
      }
    }
  }

  if(argc>3)
  {
    if(!outFileChosen && reverse) //reverse was set with argv[2]
    {
      errno_t err = strncpy_s(outFilePath, 256, argv[3], 255);
      outFileChosen = true;
      if (err)
      {
        printf("Error in copying out file path: %d\n", err);
        return 1;
      }
    }
    else if(!reverse) //out file chosen with argv[2]
    {
      reverse = (!strcmp(argv[3],"reverse"))||(!(strcmp(argv[3],"r")));
    }
  }

  if(!outFileChosen) //outFile not chosen
  {
    errno_t err = strncpy_s(outFilePath,256,inFilePath,255);
    if (err)
    {
      printf("Error in copying in file path: %d\n", err);
      return 1;
    }
    err = strncat_s(outFilePath, 256, ".out", 5);
    if (err)
    {
      printf("Error in concatinating .out: %d\n", err);
      return 1;
    }
    outFileChosen = true;
  }
}
  // =====PARSE ARGS=====
  FILE* fin, *fout;

  fin = fopen(inFilePath,"r");
  if(fin==NULL)
  {
    printf("File %s does not exist, or cannot be opened.\n",inFilePath);
  }

  fout = fopen(outFilePath,"wb");
  if(fin==NULL)
  {
    printf("Error creating file %s.\n",outFilePath);
  }

  if(reverse)
  {
    //TODO
  }
  else
  {
    fseek(fin,0,SEEK_END);
  long initial_size = ftell(fin);
  printf("Initial files size: %ld bytes.\n",initial_size);
  fseek(fin,0,SEEK_SET);

  char* in_text = malloc(initial_size*1.5); 
  char* out_text = malloc(initial_size*1.5);
  size_t chars_read = fread(in_text,1,initial_size*1.5,fin);
  size_t chars_written = 0;

  if(!encode_str(in_text,(uint8_t*)out_text, chars_read, &chars_written))
  {
    return 1;
  }

  fwrite(out_text,1,chars_written,fout);

  printf("Final file size: %lld bytes.\n",chars_written);
  
  fclose(fin);
  fclose(fout);

  free(in_text);
  free(out_text);
  }
  
  return 0;
}