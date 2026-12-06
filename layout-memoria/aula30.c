
#include <stdio.h>
#include <stdlib.h>

int varglobal2;
static int estatica2;
int varglobal = 10;
static int estatica = 20;
const int constante = 30;

int printglobal(void) {
  printf("\n\n*** DADOS inicializados (initialized DATA)");
  printf("\nEndereco de constante...........: %lld - %p",&constante,&constante);
  printf("\nEndereco de varglobal...........: %lld - %p",&varglobal,&varglobal);
  printf("\nEndereco de estatica............: %lld - %p",&estatica,&estatica);

  printf("\n\n*** DADOS NAO inicializados (uninitialized data - BSS)");
  printf("\nEndereco de varglobal2..........: %lld - %p",&varglobal2,&varglobal2);
  printf("\nEndereco de estatica2...........: %lld - %p",&estatica2,&estatica2);
  return 0;
}

int main(int argc, char *argv[], char *envp[]) {
  int *p;
  int c=1, d=2;
  char a='3', b='4';
  p=(int *) malloc(10*sizeof(int));
  
  printf("\n*** LAYOUT DE UM PROGRAMA EM MEMORIA ***\n\n");
  
  printf("\n*** CODIGO (TEXT)");
  printf("\nEndereco da funcao printglobal..: %lld - %p",&printglobal,&printglobal);
  printf("\nEndereco da funcao main.........: %lld - %p",&main,&main);
  
  printglobal(); //funcao que imprime as variaveis globais
  
  printf("\n\n*** HEAP");
  printf("\nOBS: *p -> Espaco para 10 inteiros reservado com malloc em tempo de execucao");
  printf("\nEndereco de *p..................: %lld - %p",&*p,&*p); // "&*p" corresponde a "p"
  printf("\nEndereco de p[0]................: %lld - %p",p,p); // "p" corresponde a "&p[0]"
  printf("\nEndereco de p[1]................: %lld - %p",p+1,p+1); // "p+1" corresponde a "&p[1]"
  printf("\nEndereco de p[2]................: %lld - %p",p+2,p+2);
  printf("\nEndereco de p[9]................: %lld - %p",p+9,p+3);

  printf("\n\n*** PILHA");
  printf("\nEndereco de argc................: %lld - %p",&argc,&argc);
  printf("\nEndereco de a...................: %lld - %p",&a,&a);
  printf("\nEndereco de b...................: %lld - %p",&b,&b);
  printf("\nEndereco de c...................: %lld - %p",&c,&c);
  printf("\nEndereco de d...................: %lld - %p",&d,&d);
  printf("\nEndereco de p...................: %lld - %p",&p,&p);
  
  printf("\n\n*** ARGUMENTOS DE LINHA DE COMANDO e VARIAVEIS DE AMBIENTE");
  printf("\nEndereco de argv................: %lld - %p",argv,argv);
  printf("\nEndereco de envp................: %lld - %p",envp,envp);
  
  printf("\n");
  return 0;
}