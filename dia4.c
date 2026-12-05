#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int incrementa(int *indices, int atual, int tam_alfa){
//	printf("chegou\n");
	_Bool incrementou = 0;
	int i = atual;

	for(; i >= 0; --i){
		if(indices[i] < tam_alfa - 1){
			++indices[i];
			incrementou = 1;
			break;
		}else{	
			indices[i] = 0;
		}
	}

	if(incrementou)
		return atual;
	else
		return atual + 1;
}

void montaString(char *str, char *alfa, int *indices){
	int i = 0;
	for(; i <=8 && indices[i] != -1; ++i){
		str[i] = alfa[indices[i]];
	}

	str[i] = '\0';
}

void retornaString(char *linha, int reseta){
	static int indices[9] = {-1,-1,-1,-1,-1,-1,-1,-1,-1};
	char alfa[] = "roygbv";
	static int tam_alfa = 6; 
	static int atual = 0, ponta = 0;

	if(reseta){
		for(int k = 0; k < 9; ++k){ indices[k] = -1; }
		atual = 0; ponta = 0;
		return;
	}

	//printf("%d %d %d %d %d %d %d %d\n", indices[0],indices[1],indices[2],indices[3],indices[4],indices[5],indices[6],indices[7]);	

	//for(; ponta < tam_max;){
	for(; strcmp(linha, "vvvvvvvv") != 0;){
		if(indices[atual] < tam_alfa - 1){
			++indices[atual];	
		}else if(indices[atual] >= tam_alfa - 1){
			++ponta;
			atual = incrementa(indices, atual, tam_alfa);
			indices[atual] = 0;
		}

	montaString(linha, alfa, indices);
	break;
//	printf("%s | %d %d %d %d %d %d %d %d\n", linha, indices[0],indices[1],indices[2],indices[3],indices[4],indices[5],indices[6],indices[7]);	
	}
}

int compara(char *lida, int tam, char *criada)
{
	//printf("%s %s\n", criada, lida);	
	for(int i = 0; i < tam; ++i){
		if(lida[i] == '?'){
			continue;
		}else if(lida[i] == criada[i]){
			continue;
		}else{
			return 0;
		}
	}
	return 1;
}

void limpa(char *str){
	for(int i = 0; i < strlen(str); ++i){
		if(str[i] == ' ' || str[i] == '\n')
			str[i] = '\0';
	}
}

int main(int argc, char *argv[]){
	char *linha = malloc(sizeof(char) * 12);
	char lida[100], criada[200];
	int total = 0, instrucoes;
	FILE *arq = fopen("day4_input.txt","r");

	if(arq == NULL)
		return 1;

	while(fgets(lida, 11, arq) != NULL){

		limpa(lida);
		while(strlen(lida) != 0){
		retornaString(linha, 0);

		for(int k = 0; k < 10; ++k){ strcat(criada, linha); }

		instrucoes = strlen(linha);

		if(compara(lida, strlen(lida) , criada)){
		//	printf("%ld %s Instrucoes: %d %s\n", strlen(lida), lida, instrucoes, linha);
			criada[0] = '\0';
			total += instrucoes;
			retornaString(linha, 1);

			break;
		}
		criada[0] = '\0';
		}

	}

	printf("Total: %d\n", total);
	return 0;
}

