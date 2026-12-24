/*
    Filename: _3_putc_fputc.c
    Ex3: Write custom/random chars into a file

    #include <stdio.h>
    int fputc(int ch, FILE *stream)
    int putc(int ch, FILE* stream);

    - Parameters

        • c (int): The character to be written. Although passed as an int, the function internally converts it to an unsigned char 
        before writing it to the stream.
        • stream (FILE *): A pointer to the FILE object that identifies the output stream (e.g., stdout, stderr, or a file pointer 
        returned by fopen()).

    - Return Value

        • On success: Returns the character written, converted to an unsigned char and cast back to an int (a non-negative 
        value).
        • On failure: Returns EOF (a negative integer, usually -1) and sets the stream's error indicator (ferror(stream)).


    +------------------+--------------------------------------+--------------------------------------+
    | Feature          | putc(ch, stream)                     | fputc(ch, stream)                    |
    +------------------+--------------------------------------+--------------------------------------+
    | Signature        | int putc(int ch, FILE *stream)       | int fputc(int ch, FILE *stream)      |
    | Implementation   | May be a macro or a function         | Guaranteed to be a true function     |
    | Side effects     | Unsafe if stream has side effects    | Evaluates arguments once             |
    | Function pointers| Cannot reliably take &putc           | Safe to take &fputc as callback      |
    | Return / errors  | Returns written char or EOF          | Same                                 |
    +------------------+--------------------------------------+--------------------------------------+

    
    - putc() on Cross-Compilers:

        Desktop systems (like Linux with glibc) typically map putc() to a thread-safe function (_IO_putc) to handle mutex 
        locking across threads. 
        However, cross-compilers for bare-metal or RTOS environments prioritize minimal RAM/flash footprint and low 
        overhead, meaning they often use classic buffer-manipulation macros.
        Here is how common cross-compiler standard libraries handle putc(int c, FILE 
        *stream):

    +----------+-------------------------------------+---------------------------------------+---------------------------------------+
    | Library  | Typical Target                      | putc() Implementation                 | Side-Effect Risk                      |
    +----------+-------------------------------------+---------------------------------------+---------------------------------------+
    | Newlib   | ARM Cortex-M, RISC-V                | Macro (__sputc_r)                     | High (evaluates stream twice; c once) |
    | picolibc | Embedded / Bare-metal               | Function or simple macro              | Low to Moderate (depends on config)   |
    | musl     | Embedded Linux                      | Function (putc wraps fputc)           | Safe (evaluates arguments once)       |
    | AVR-Libc | 8-bit AVR                           | Function (fputc alias)                | Safe (evaluates arguments once)       |
    +----------+-------------------------------------+---------------------------------------+---------------------------------------+

*/

#include <stdio.h>
#include <stdlib.h> 

#define FILENAME "alphabet.txt"

//#define UPPERCASE 

int main(void){
    int c = 0; 
    int  count = 0;
    FILE *pfile = fopen(FILENAME, "w");
    if( pfile == NULL) perror("error opening file");    
    else{
        /* Type  uppercase letters */
        #if defined(UPPERCASE)
        for( c  = 'A'  ; c   <= 'Z' ; c++){
            fputc( c , pfile);
        }
        #else
        /* or: Generate random uppercase letters */
        
        srand(*((int*)pfile));
        for(count = 0 ; count < 20 ; count++){
            c = rand()%('Z' - 'A' +1) + 'A' ; 
            fputc( c , pfile);
        }
        #endif

        fclose(pfile);
    }
    return 0;
}




