#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define debug 0

size_t procura(int x, int y, int i2, int j2, char mapa[142][142], size_t max){
	int xInicial = x, yInicial = y;
	int i2Inicial = i2, j2Inicial = j2;
	size_t contador = 0;
	int distancia = i2 - x + j2 - y;
	int diferencaP1 = i2 - x + j2 - y;
	int diferencaP2;
	int diferencaP3;
	int diferencaP4;

	if(debug > 1)
	printf("recebi x = %d y = %d (%d, %d) dif %d\n",x,y, i2, j2, diferencaP1);

	for(--y, --j2; y >= 0; --y, --j2){
		x = xInicial;
		i2 = i2Inicial;

		for(++x, ++i2; i2 < max; ++x, ++i2){

			if(yInicial > j2)
				diferencaP1 = i2 - xInicial + yInicial - j2;
			else
				diferencaP1 = i2 - xInicial + j2 - yInicial;

			if(i2Inicial > x)
				diferencaP2 = j2Inicial - y + i2Inicial - x;
			else
				diferencaP2 = j2Inicial - y + x - i2Inicial;

			diferencaP3 = x - xInicial + yInicial - y;

			if(mapa[x][y] == '#' && mapa[i2][j2] == '#' && diferencaP1 == diferencaP2 && diferencaP3 == distancia){

				if(debug)
				printf("top xInicial (%d, %d) P2Inicial (%d, %d) - x (%d, %d) p (%d, %d) diferenca %d diferencaP3 %d\n", xInicial, yInicial, i2Inicial, j2Inicial, x, y, i2, j2, diferencaP1, diferencaP2);
				++contador;
			}
		}

	}

	return contador;
}


int main(int argc, char *argv[]){
	char mapa[142][142] = {0};
	FILE *arq = fopen("day3_input.txt", "r");
	size_t contador = 0, max = 142;

	for(int n = 0; n < max; max = strlen(mapa[0]), ++n){ fscanf(arq, "%s", mapa[n]); }

	max = strlen(mapa[0]);

	for(int x = 0; x < max; ++x){
		for(int y = 0; y < max; ++y){

			if(mapa[x][y] == '#'){
				for(int i = 1; x + i < max && y + i < max; ++i){
					if(mapa[x][y+i] == '#' && mapa[x+i][y] == '#' && mapa[x+i][y+i] == '#')
						++contador;
				}

			}
		}
	}
	
	printf("%ld\n", contador);		

	for(int x = 0; x < max; ++x){
		for(int y = 0; y < max; ++y){

			if(mapa[x][y] == '#'){
				

				for(int i2 = x + 1; i2 < max; ++i2){
					//printf("i2 = %d\n", i2);
					for(int j2 = y + 1; j2 < max; ++j2){
					//	printf("i2 = %d j2 = %d\n", i2, j2);
						if(mapa[i2][j2] == '#')	
							contador +=	procura(x, y, i2, j2, mapa, max);
					} 
					

				}

			}
		}
	}

	printf("Total: %ld\n", contador);
	return 0;	
}

