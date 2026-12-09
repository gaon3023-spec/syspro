#include <stdio.h>
#include <stdlib.h>
#include <signal.h>
#include <sys/types.h> 
int main() 
{
   int pid, child, status;
   pid = fork();
   if (pid == 0) {
      printf("Child 0] Started! pid = %d \n", getpid( ));
      exit(1);
   }
   child = wait(&status);
   printf("parent killed - last child id = %d\n", getpid());
    status>>8;
}


