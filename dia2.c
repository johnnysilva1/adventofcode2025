#include <stdio.h>
#include <stdlib.h>
#include <string.h>


typedef struct letra {
	size_t r;
	size_t o;
	size_t y;
	size_t g;
	size_t b;
	size_t v;
} letra;

/*r o 1
r y 2
r g 3
r b 4
r v 5
r r 6

obbvb
roygbv roygbv roygbv roygbvroygbvroygbvroygbvroygbv
*/

const letra r = {6, 1, 2, 3, 4, 5};
const letra o = {5, 6, 1, 2, 3, 4};
const letra y = {4, 5, 6, 1, 2, 3};
const letra g = {3, 4, 5, 6, 1, 2};
const letra b = {2, 3, 4, 5, 6, 1};
const letra v = {1, 2, 3, 4, 5, 6};
size_t cr = 0;
size_t co = 0;
size_t cy = 0;
size_t cg = 0;
size_t cb = 0;
size_t cv = 0;

size_t retornaValor(char atual, char proximo){
	const letra *l;	

	switch(atual){
		case 'r':
			l = &r;
			break;

		case 'o':
			l = &o;
			break;

		case 'y':
			l = &y;
			break;

		case 'g':
			l = &g;
			break;

		case 'b':
			l = &b;
			break;

		case 'v':
			l = &v;
			break;

		default:
			printf("Poxa\n");
			exit(1);
			break;
	}		

	switch(proximo){
		case 'r':
			++cr;
			return l->r;
			break;

		case 'o':
			++co;
			return l->o;
			break;

		case 'y':
			++cy;
			return l->y;
			break;

		case 'g':
			++cg;
			return l->g;
			break;

		case 'b':
			++cb;
			return l->b;
			break;

		case 'v':
			++cv;
			return l->v;
			break;

		default:
			printf("Poxa 2 %c\n", proximo);
			exit(1);
			break;
	}
}

int main(int argc, char *argv[]){
	char linha[991], atual = 'r';
	size_t contador = 0, n = 0;
	FILE *arq = fopen("in", "r");
	fgets(linha, 991, arq);

	for(n = 0; linha[n] != '\n' && linha[n] != '\0' && n <= strlen(linha) - 1; ++n){
		contador += retornaValor(atual, linha[n]);
		atual = linha[n];
	}		

	printf("%ld\n", contador);
	contador = 0;
	n = 0;
	atual = 'r';

	for(; cr != 0; --cr, ++n){ linha[n] = 'r'; }		
	for(; cv != 0; --cv, ++n){ linha[n] = 'v'; }		
	for(; cb != 0; --cb, ++n){ linha[n] = 'b'; }		
	for(; cg != 0; --cg, ++n){ linha[n] = 'g'; }		
	for(; cy != 0; --cy, ++n){ linha[n] = 'y'; }		
	for(; co != 0; --co, ++n){ linha[n] = 'o'; }		

	for(n = 0; linha[n] != '\n' && linha[n] != '\0' && n <= strlen(linha) - 1; ++n){
		contador += retornaValor(atual, linha[n]);
		atual = linha[n];
	}		

	printf("%ld\n", contador);

	return 0;
}

