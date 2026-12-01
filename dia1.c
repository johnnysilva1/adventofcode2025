#include <stdio.h>
#include <stdlib.h>

int ehmaior(int a, int b){
	if(a > b)
		return 1;
	else
		return 0;
}

int ehmenor(int a, int b){
	if(a < b)
		return 1;
	else
		return 0;
}

int main(int argc, char *argv[]){
	int num[1000] = {0}, maior = 0, menor = 1000, primeiro, segundo, terceiro, n;

    FILE *file = fopen("day1_input.txt", "r");
	
	while(fscanf(file, "%d", &n) == 1){
		num[n]++;
	}

	for(n = 0; n <= 999; ++n){
		if(ehmaior(num[n], maior)){
			primeiro = n;
			maior = num[n];
		}
	}

	num[primeiro] = 0;
	maior = 0;

	for(n = 0; n <= 999; ++n){
		if(ehmaior(num[n], maior)){
			segundo = n;
			maior = num[n];
		}
	}

	num[segundo] = 0;
	maior = 0;

	for(n = 0; n <= 999; ++n){
		if(ehmaior(num[n], maior)){
			terceiro = n;
			maior = num[n];
		}
	}

	printf("Primeiro número mais frequente %d\n", primeiro);
	printf("Segundo número mais frequente %d\n", segundo);
	printf("Terceiro número mais frequente %d\n", terceiro);
	printf("%d\n\n\n", primeiro * segundo * terceiro);


	for(n = 0; n <= 999; ++n){
		if(num[n] != 0 && ehmenor(num[n], menor)){
			primeiro = n;
			menor = num[n];
		}
	}

	num[primeiro] = 999;
	menor = 1000;


	for(n = 0; n <= 999; ++n){
		if(num[n] != 0 && ehmenor(num[n], menor)){
			segundo = n;
			menor = num[n];
		}
	}

	num[segundo] = 999;
	menor = 1000;

	for(n = 0; n <= 999; ++n){
		if(num[n] != 0 && ehmenor(num[n], menor)){
			terceiro = n;
			menor = num[n];
		}
	}


	printf("Primeiro número menos frequente %d\n", primeiro);
	printf("Segundo número menos frequente %d\n", segundo);
	printf("Terceiro número menos frequente %d\n", terceiro);
	printf("%d\n", primeiro * segundo * terceiro);

	return 0;
}
