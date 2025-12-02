#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "modem.h"
#include "inet.h"

#define BUFFSIZ 2000

main(argc, argv)
        int             argc;
        char           *argv[];
{
    char            datafile[30], **av;
    FILE           *fp;
    unsigned long   i, length = 0; // Total bytes to be received
    unsigned        header = 0;
    unsigned char   buff[BUFFSIZ], *ch;
    int             j;
    
    av = argv;
    av++;
    if (argc > 2) {
        while ((*av)[0] == '-') {
            switch ((*av)[1]) {
                case 'h':  // -h:header mode (receiver expects 4-byte file length at start)
                    header = 1;
                    break;
                default:
                    printf("Illegal option: %s... usage: ", *(av));
                    exit(1);
                    break;
            }
            argc--;
            av++;
        }
    }
    if (argc > 1)
        strcpy(datafile, (*av));
    else {
        printf("Require filename\n");
        exit(1);
    }
    
    if ((fp = fopen(datafile, "wb")) == NULL) {
        printf("File not exist\n");
        exit(1);
    }
    init_rv_server();
    init_rv_client();
    forward_mode();
    
    if (header) {
        ch = (unsigned char *) &length;
        while (com_in() != SOH);
        for (j = 0; j < 4; j++) {
            ch[j] = com_in(); // Read file length bytes
        }
    } else {
        printf("Input file size, please.\n");
        printf("File size = ");
        scanf("%ld", &length);
        getchar();
        printf("Now I start receiving. Hit return key.\n");
        while (1) {
            if (getchar() == '\n')
                break;
        }
    }
    printf("Receiving start.\n\n");
    while (com_in() != STX); // STX indicates data transmission begins
    for (i = 0; i < length; i++) {
        fputc(com_in(), fp);
    }
    printf("Receiving finished.\n");
    fclose(fp);
    close(rv_serversockfd);
    close(rv_clientsockfd);
}

