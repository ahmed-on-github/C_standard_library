/*
    Filename: _2_gets_fgets.c
    Ex2:  Read a file, print it line-by-line

        #include <stdio.h>
        char * fgets(char *buf, int num, FILE *stream);
        char *gets(char *str);

    - Getting string from stream:
        Reads chars from stream and stores them in a c string buffer (buf) until (num-1)
        characters are read ,
        or a newline is read, 
        or an EOF is read, whichever is read 1st

    - A newline char is added to the buffer string as a valid char
    - A null terminating char is automatically appended to the read chars copied to the string buffer
     
    - Parameters: 
        - buf: Address of array to store the read string
        - num: Max number of chars to be read into buf, including '\0'
        - stream: Pointer to the file object identifying the input stream (Can use stdin)

    - Return Value: 
        - On success, returns (buf)
        - A. If EOF is read after reading at least a single char, NULL is returned and EOF indicator (feof) is set.
                Checked by "int feof(FILE *stream);", declared inside <stdio.h> 
        - B. If EOF is read before reading any char, NULL is returned and (buf) remains unchanged.
        - C: If an error occurs, error indicator (ferror) is set, NULL is returned and (buf) remains unchanged.
                Checked by "int ferror(FILE *stream);", declared inside <stdio.h> 

    - gets() is a legacy C standard library function (declared in <stdio.h>) that reads a line of text
    from standard input (stdin) into a character array until it encounters a newline or end-of-file (EOF). It can be used for buffer overflow attack by injecting malicious binary code and jumping to its execution.
    - Because it performs no bounds checking, it was officially removed from the C11 standard 
    and should never be used in modern C programming.
*/

#include <stdio.h>

#define FILENAME "myfile2.txt"
#define BUFF_SIZE 256

int main(void){
    FILE *pfile = NULL;
    char mystr [BUFF_SIZE] = {0};
    
    pfile = fopen(FILENAME, "r");
    if(pfile == NULL)  perror("Error opening file");
    else {
        do{ 
            if( fgets(mystr, BUFF_SIZE, pfile) != NULL )   printf("%s\r\n",mystr); /*fgets() reads a full line or max of BUFF_SIZE within a line */
            else if ( ferror(pfile) ) {perror("Error reading file"); break; }
            else if ( feof(pfile) ){ printf("file is empty or EOF is reached\r\n"); break; }
            else {} /*nothing*/
        }while(1);
        fclose(pfile);
    }
    return 0;
}

