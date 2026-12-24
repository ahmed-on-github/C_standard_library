/*
    Filename: _4_puts_fputs.c
    Ex4: Append messages into a log file

    #include <stdio.h>
    int fputs(const char *str, FILE *stream);
    int puts(const char *str);

    The fputs() function in C writes a null-terminated string to a specified output 
    stream (such as a file or stdout) without writing the terminating null char '\0'.

    • str: A pointer to the null-terminated string you want to write.

    • stream: A pointer to the FILE object representing the output stream (e.g., a 
    file opened with fopen(), stdout, or stderr).

    • Return Value: Returns a non-negative integer on success (often the number of characters 
    written, including the newline ), or EOF (-1) if a write error occurs.
    
    +----------+--------------------------------+-------------------+----------------------------------------+
    | Feature  | fputs()                        | puts()            | fprintf()                              |
    +----------+--------------------------------+-------------------+----------------------------------------+
    | Dest     | Any FILE* stream               | stdout only       | Any FILE* stream                       |
    | Newline  | Does not append automatically  | Appends \n        | Does not append automatically          |
    | Format   | Plain string only              | Plain string only | Supports format specifiers (%d, %s...) |
    +----------+--------------------------------+-------------------+----------------------------------------+


    Binary data limitation: Because fputs() stops reading when it hits a '\0' byte, 

    use fwrite() instead when writing binary data or buffers that may contain 
    embedded null bytes.

    Passing an untrusted string directly as the format argument in fprintf(fp, 
    user_str) can cause format-string vulnerabilities;
    fputs(user_str, fp) avoids this entirely.

*/



#include <stdio.h>

#define FILENAME "log.txt"

int main(int argc, char **argv){
    char buf [100] = {0};
    FILE *pfile = fopen(FILENAME, "a");
    if(pfile == NULL) perror("Error opening file");
    else{ 
        snprintf(buf , sizeof(buf), "main program called with %d arguments, argv = 0x%p\r\n", argc, argv); /* Ignore this for now */
        if( fputs(buf, pfile ) == EOF) perror("Error writing file");
        fclose(pfile);
    }
     return 0;
}
