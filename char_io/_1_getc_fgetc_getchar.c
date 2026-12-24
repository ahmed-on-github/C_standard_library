/*
    Filename: _1_getc_fgetc_getchar.c
    Ex1: counts number of '$' signs in a file read by stream "pfile"

        #include <stdio.h>
        int  fgetc(FILE *stream); /* returns read char from file stream or EOF on end-of-file or error 
        int   getc(FILE *stream); /* returns read char from file stream or EOF on end-of-file or error 
                Checked by "int feof(FILE *stream);", declared inside <stdio.h> 
                Checked by "int ferror(FILE *stream);", declared inside <stdio.h> 



                      | getchar()                                     | getc(stream)                 | fgetc(stream)
Feature               |                                               |                              |
----------------------------------------------------------------------------------------------------------------
Source Stream         |  Fixed to stdin                               |  Any FILE *                  | Any FILE *
                      |                                               |                              |
                      |                                               |                              |
Implementation        |  Macro or function (could be inlined)         |  (Same)                      | Guaranteed function
                      |                                               |                              |
                      |                                               |                              |
Function Pointers     |  Not guaranteed (&getchar may fail if macro)  |  (Same)                      | Guaranteed (&fgetc)
                      |                                               |                              |
                      |                                               |                              |
Argument Side Effects |  N/A (no arguments)                           |  Unsafe (may evaluate twice) | Safe (evaluates argument  once)
----------------------------------------------------------------------------------------------------------------


    //  UNSAFE: files[i++] might increment 'i' more than once If getc() is defined as a macro, and evaluates files[i++] more than once 
    int c = getc(files[i++]);        

    
*/

#include <stdio.h>

#define FILENAME "myfile1.txt"

int main(void){
    FILE *pfile = NULL;
    int c,  n = 0;

    pfile = fopen(FILENAME , "r");

    if(pfile == NULL) perror("Error opening file");
    else {
        do{
            c = fgetc(pfile);
            if( c == EOF ){ 
                if( feof(pfile) ) printf("EOF is reached\r\n");
                else if ( ferror(pfile) ) perror("Error reading file");
                else { /* Nothing */ }
            }
            else
                n += (c == '$');

        }while( c != EOF);

        fclose(pfile);
        printf("File %s contains %d \'$\' sign%s\r\n", FILENAME, n, (n == 1)?" ":"s");
    }
    puts("\nPress any key to continue\n");
    getchar();
    return 0;
}
