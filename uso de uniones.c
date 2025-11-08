/*
 ============================================================================
 Name        : uso.c
 Author      : 
 Version     :
 Copyright   : Your copyright notice
 Description : Hello World in C, Ansi-style
 ============================================================================
 */

#include <stdio.h>
#include <stdlib.h>

//union que presenta su funcion mediante float, double y long double
union floatingPoint {
	float f;
	double d;
	long double x;
};

int main(void) {
	setbuf(stdout, NULL); //permite enviar los datos inmediatamente a la consola sin esperar a que todos los valores se llene, respetando el orden de impresion y lectura
	union floatingPoint FloatingPoint;

	puts("Probaremos el uso de uniones");

	puts("Dame un valor flotante");
	scanf("%f", &FloatingPoint.f);
	printf("valor del float en la union: %.2f \n", FloatingPoint.f);
	printf("valor del doble en la union: %.2lf \n", FloatingPoint.d);
	printf("valor del long double en la union: %.2Lf \n", FloatingPoint.x);

	puts("Dame un valor doble");
	scanf("%lf", &FloatingPoint.d);
	printf("valor del float en la union: %.2f \n", FloatingPoint.f);
	printf("valor del doble en la union: %.2lf \n", FloatingPoint.d);
	printf("valor del long double en la union: %.2Lf \n", FloatingPoint.x);

	puts("Dame un valor long doble");
	scanf("%Lf", &FloatingPoint.x);
	printf("valor del float en la union: %.2f \n", FloatingPoint.f);
	printf("valor del doble en la union: %.2lf \n", FloatingPoint.d);
	printf("valor del long double en la union: %.2Lf \n", FloatingPoint.x);
	return 1;
}
