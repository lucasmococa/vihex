#include <stdio.h>
#include <stdlib.h>

int main (int argc, char *argv[]) {
    if (argc < 2){
        fprintf(stderr, "Use: %s <arquivo>\n", argv[0]);
        return EXIT_FAILURE;
    }
    if (argc > 2){
        fprintf(stderr, "Muitos argumentos foram passados!\n");
        return EXIT_FAILURE;
    }
    //Variaveis
    FILE *pfile = fopen(argv[1], "rb"); //arquivo dado como parametro
    if (pfile == NULL){
        fprintf(stderr, "Arquivo inválido\n");
        return EXIT_FAILURE;
    }
    
    unsigned char buffer[1024]; //leitura do conteúdo arquivo
    size_t num_of_bytes = fread(buffer,sizeof(unsigned char), sizeof(buffer), pfile);

    //Imprimindo em hexadecimal
    for (int i = 0; i<num_of_bytes; i++){
         printf("%02X ", buffer[i]);
    }
    printf("\n");  

    if (ferror(pfile)) {
        perror("Erro durante a leitura\n");
        fclose(pfile);
        return EXIT_FAILURE;
    }
    printf("\nnumero de bytes é: %ld\n", num_of_bytes);
    
    fclose(pfile);
    return 0;
}