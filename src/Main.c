#include <stdio.h>
#include <stdlib.h>
 // Vai buscar todos os ficheiros de cabeçalho do projeto
#include "Estruturas.h"
#include "Utils.h"
#include "Produtos.h"
#include "Vendas.h"
#include "Relatorios.h" 

int main() {
    int opcao = 0;
    // Ao abrir o programa vai aos ficheiros e carrega os dados para as listas ligadas
    Produto* listaProdutos = carregarProdutos();
    Venda* listaVendas = carregarVendas();
    ItemVenda* listaItens = carregarItens();

 
    do { // Ciclo infinito do menu principal que só é quebrado com a opção de fechar o programa
        limparEcra();
        mostrarMenu();

        // Lê o valor introduzido pelo utilizador
        if (!lerInteiro(&opcao)) opcao = -1;

        // Dispara a função correspondente á opção introduzida e chama a função que vai executar o pretendido com cada opção
        switch (opcao) {
        case 1:
            gerirProdutos(&listaProdutos);
            break;
        case 2:
            gerirVendas(&listaVendas, &listaItens, listaProdutos);
            break;
        case 3:
            mostrarEstatisticas(listaProdutos, listaVendas);
            pausarEcra();
            break;
        case 4:
            menuFaturacao(listaVendas, listaItens, listaProdutos);
            break;
        case 5:
            printf("\nA encerrar...\n");

            // Limpa as listas ligadas para libertar memoria
            Produto* p = listaProdutos;
            while (p != NULL) {
                Produto* aux = p;     
                p = p->proximo;       
                free(aux);            
            }

            Venda* v = listaVendas;
            while (v != NULL) {
                Venda* aux = v;
                v = v->proximo;
                free(aux);
            }

            ItemVenda* i = listaItens;
            while (i != NULL) {
                ItemVenda* aux = i;
                i = i->proximo;
                free(aux);
            }

            pausarEcra();
            break;
        default:
            printf("\nEntrada invalida. Introduza um numero entre 1 e 5.\n");
            pausarEcra();
        }
    } while (opcao != 5); // Loop infinito

    return 0; 
}