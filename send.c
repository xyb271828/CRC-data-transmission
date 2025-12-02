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
    char            datafile[30], **av, cc;
    FILE           *fp;
    unsigned        header = 0;
    unsigned char   intbuf[BUFFSIZ], *ch;
    unsigned long   i, length; // File length in bytes
    int             j;
    int             sockfd;
    struct sockaddr_in serv_addr;
    
    av = argv;
    av++;
    if (argc > 2) {
        while ((*av)[0] == '-') {
            switch ((*av)[1]) {
                case 'h': // -h → send a file-size header (SOH + 4 bytes)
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
    
    if ((fp = fopen(datafile, "rb")) == NULL) {
        printf("File not exist\n");
        exit(1);
    }
    init_sd_client();
    init_sd_server();
    forward_mode();
    
    fseek(fp, 0L, 0);
    fseek(fp, 0L, 2);
    length = ftell(fp);
    fseek(fp, 0L, 0);
    
    if (header) {
        ch = (unsigned char *) &length;
        com_out(SOH);
        for (j = 0; j < 4; j++) {
            com_out(ch[j]); // Send file-size as 4 bytes (little-endian)
        }
    } else {
        printf("File size is %ld byte.\n", length);
        printf("Everything is ready, hit return key.\n");
        while (1) {
            if (getchar() == '\n')
                break;
        }
    }
    printf("Sending start.\n\n");
    com_out(STX);
    for (i = 0; i < length; i++) {
            com_out(fgetc(fp)); // Send payload byte-by-byte
    }
    printf("Sending finished.\n");
    fclose(fp);
    close(sd_clientsockfd);
    close(sd_serversockfd);

}

