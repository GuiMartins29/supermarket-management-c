#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "Utils.h"

void mostrarMenu() { // Imprime o menu principal na consola
    printf("\n========================================\n");
    printf("        GESTAO DE SUPERMERCADOS         \n");
    printf("========================================\n");
    printf("1. Gestao de produtos\n");
    printf("2. Gestao de vendas\n");
    printf("3. Estatisticas\n");
    printf("4. Faturacao\n");
    printf("5. Sair\n");
    printf("========================================\n");
    printf("Escolha: ");
}


int lerInteiro(int* destino) { // Lê um inteiro introduzido de forma segura 
    char buf[100]; // Cria um buffer para guardar oque for introduzido

    // Lê tudo oque foi introduzido, incluindo o Enter e tenta apanhar só o inteiro
    if (fgets(buf, sizeof(buf), stdin) && sscanf(buf, "%d", destino) == 1) {
        return 1;
    }
    return 0;
}


int lerFloat(float* destino) { // Lê numeros com casas decimais independente de usarem ponto ou virgula
    char buf[100];

    if (fgets(buf, sizeof(buf), stdin)) {
        
        for (int i = 0; buf[i]; i++) { // Percorre oque foi inserido e caso exista uma virgula substitui por um ponto
            if (buf[i] == ',') buf[i] = '.';
        }

        if (sscanf(buf, "%f", destino) == 1) { // Converte para float
            return 1;
        }
    }
    return 0;
}

void lerString(char* dest, int tam) { // Lê uma string introduzida e limpa o Enter 

    if (fgets(dest, tam, stdin)) {
        size_t l = strlen(dest); // Retorna o tamanho da string (com o Enter)

		if (l > 0 && dest[l - 1] == '\n') {// Apanha o Enter e substitui por \0 (terminador nulo)
            dest[l - 1] = '\0';
        }
    }
}


void limparEcra() { // Apaga tudo oque está na consola para limpar o ecrã

#ifdef _WIN32
    system("cls");   // Windows
#else
    system("clear"); // macOS e Linux
#endif
}


void pausarEcra() { // Pausa o programa enquanto espera o utilizador premir Enter para continuar
    printf("\nPrima Enter para continuar");
    char t[2]; // Fica à espera do Enter
    fgets(t, 2, stdin);
}