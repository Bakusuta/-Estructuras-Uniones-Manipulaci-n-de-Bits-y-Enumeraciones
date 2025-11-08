/*
 ============================================================================
 Name        : empaquetar.c
 Author      : 
 Version     :
 Copyright   : Your copyright notice
 Description : Hello World in C, Ansi-style
 ============================================================================
 */

#include <stdio.h>
#include <stdlib.h>

#define INICIAL 1
#define CANTIDAD 4
#define PASO 8
#define MASK1 4278190080
#define MASK2 16711680
#define MASK3 65280
#define MASK4 255
#define INICIALIZACION 0
#define RECORRIDO 8
#define DATO1 24
#define DATO2 16
#define DATO3 8
#define ESPACIO 31

//inicializacion de funciones
void charaBits(unsigned char caracter);
void intaBits(unsigned int entero);
unsigned int packCharacters(char caracter[4]);
void unpackCharacters(unsigned int paquete, char *c1, char *c2, char *c3, char *c4);

//inicializacion de variables caracteres
char caracteres[CANTIDAD] = {INICIALIZACION};
char u1, u2, u3, u4;


int main(void) {
	setbuf(stdout, NULL); //permite enviar los datos inmediatamente a la consola sin esperar a que todos los valores se llene, respetando el orden de impresion y lectura
	puts("vamos a empaquetar 4 digitos para luego desempaquetarlos y probar mascaras");
	puts("Ingresa 4 caracteres (recuerda que se consideran los primeros 4 que escribas)");
	puts("ingresa un digito:");
	scanf("%s", caracteres);
	for(int contador = INICIALIZACION; contador < CANTIDAD; contador++){ //imprime los caracteres a binarios
		printf("caracter %d: ", contador + INICIAL);
		charaBits(caracteres[contador]); //se dirije a la funcion que muestra caracter en binario
		printf("\n");
	}

	unsigned int guardado = packCharacters(caracteres); //empaqueta los 4 caracteres a binario
	printf("Archivo empaquetado(bit más significativo a menos significativo): \n");
	intaBits(guardado); //muestra los 4 valores empaquetados
	printf("\t (0x%08X)\n", guardado); //muestra el valor hexadecimal del paquete

	unpackCharacters(guardado, &u1, &u2, &u3, &u4); //desempaqueta y divide los valores

	//muestra los valores
			printf("caracter 1:");
			charaBits(u1);
			printf("\n");
			printf("caracter 2:");
			charaBits(u2);
			printf("\n");
			printf("caracter 3:");
			charaBits(u3);
			printf("\n");
			printf("caracter 4:");
			charaBits(u4);
			printf("\n");
	return INICIAL;
}

void charaBits(unsigned char caracter){ //muestra de valor caracter a bit
	for(int contador = RECORRIDO - INICIAL; contador >= INICIALIZACION; --contador){ //contador de los 8 bits
		putchar((caracter & (INICIAL << contador)) ? '1' : '0'); //detecta si el numero debe ser 0 o 1
	}
}

void intaBits(unsigned int entero){ //muestra de valor entero a bit
	for(int contador = ESPACIO; contador >= INICIALIZACION; --contador){
		putchar((entero & (INICIAL << contador)) ? '1' : '0'); //muestra el digito si es 0 o es 1 utilizando una comparación con un 1 sin signo al contador
		if (contador % RECORRIDO == INICIALIZACION && contador != INICIALIZACION) {
			putchar(' ');
		}
	}
}

unsigned int packCharacters(char caracter[CANTIDAD]){ //empaqueta los valores a bits
	unsigned int paquete = INICIALIZACION; //inicializa donde lo va a devolver el empaquetado
	paquete = caracter[INICIALIZACION]; //guarda el primer caracter
	for(int contador = INICIAL; contador < CANTIDAD; contador++){ //lee los 4 caracteres
		paquete <<= RECORRIDO; //se recorre 8 bits para darle un salto
		paquete |= caracter[contador]; //va metiendo los 4 caracteres en el empaquetado
	}
	return paquete; //regresa el empaquetado
}

void unpackCharacters(unsigned int paquete, char *c1, char *c2, char *c3, char *c4){ //funcion para desempaquetar
	//se ingresan los valores de cada caracter bits con las mascaras
	*c1 = ((paquete & MASK1) >> DATO1);
	*c2 = ((paquete & MASK2) >> DATO2);
	*c3 = ((paquete & MASK3) >> DATO3);
	*c4 = (paquete & MASK4);

}

