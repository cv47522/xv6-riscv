#include "kernel/types.h"
#include "kernel/fcntl.h"
#include "user/user.h"
#include "kernel/riscv.h"

#define DATASIZE (8*4096)

char data[DATASIZE];

int
main(int argc, char *argv[])
{
  if(argc != 2){
    printf("Usage: secret the-secret\n");
    exit(1);
  }

  printf("data at %p\n", data);
  strcpy(data, "This may help."); // data at 0x1010

  printf("data+16 at %p\n", data+16);
  strcpy(data + 16, argv[1]); // secret starts from addr 0x1020

  printf("data+16+sizeof(*argv[1]) at %p\n", data+16+sizeof(*argv[1]));

  exit(0);
}

