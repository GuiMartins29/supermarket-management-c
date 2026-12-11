#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "Relatorios.h"
#include "Utils.h"

void mostrarEstatisticas(Produto* listaProdutos, Venda* listaVendas) {
    limparEcra();
    int totalProdutos = 0, totalVendas = 0;
    float valorTotalFaturado = 0.0f;

    // Conta o numero total de produtos existentes
    Produto* atualP = listaProdutos;
    while (atualP != NULL) {
        totalProdutos++;
        atualP = atualP->proximo;
    }

    // Conta o numero total de vendas e soma o seu valor
    Venda* atualV = listaVendas;
    while (atualV != NULL) {
        totalVendas++;
        valorTotalFaturado += atualV->precoTotal;
        atualV = atualV->proximo;
    }

    // Escreve na consola as estatisticas obtidas
    printf("\n========================================\n");
    printf("              ESTATISTICAS              \n");
    printf("========================================\n");
    printf(" Numero total de produtos: %d\n", totalProdutos);
    printf(" Numero total de vendas: %d\n", totalVendas);
    printf(" Valor total faturado: %.2f euros\n", valorTotalFaturado);
    printf("========================================\n");
}

long converterDataParaNumero(char* data) {
    int d, m, a;

    // Procura 3 numeros separados por barras
    if (sscanf(data, "%d/%d/%d", &d, &m, &a) == 3) {
       
        if (a > 1000 && m >= 1 && m <= 12 && d >= 1 && d <= 31) {
            // Exemplo da logica - 2026 * 10000 + 5 * 100 + 19 = 20260519
            return a * 10000 + m * 100 + d;
        }
    }
    return 0; 
}

void menuFaturacao(Venda* listaVendas, ItemVenda* listaItens, Produto* listaProdutos) {
    int opcaoFiltro;

	// Loop infinito do menu de faturação, só é quebrado ao selecionar a opção de voltar ao menu principal
    do {
        limparEcra();
        printf("\n--- FATURACAO ---\n");
        printf("1. Pesquisar todos os produtos\n");
        printf("2. Por produto especifico\n");
        printf("3. Voltar ao menu principal\n");
        printf("Escolha: ");

        // Se nao for introduzido um numero inteiro volta ao inicio do loop
        if (!lerInteiro(&opcaoFiltro)) {
            printf("Opcao invalida! Escolha 1, 2 ou 3.\n");
            pausarEcra();
            continue;
        }

		// Sai do loop e retorna ao menu principal
        if (opcaoFiltro == 3) {
            return;
        }

        // Verifica se meteu um numero que nao esta no menu
        if (opcaoFiltro != 1 && opcaoFiltro != 2) {
            printf("Opcao invalida! Escolha 1, 2 ou 3.\n");
            pausarEcra();
            continue;
        }

        unsigned int codFiltro = 0;

        // Se escolheu pesquisar por um produto especifico
        if (opcaoFiltro == 2) {
            int tempCod = 0;
            printf("Codigo do produto (ou 0 para cancelar e voltar): ");

            // Fail-Fast: Lixo no teclado
            if (!lerInteiro(&tempCod)) {
                printf("Entrada invalida! A regressar ao menu...\n");
                pausarEcra();
                continue;
            }

            // Volta atrás
            if (tempCod <= 0) {
                continue;
            }

            // Verifica se o produto existe
            Produto* p = listaProdutos;
            int produtoExiste = 0;
            while (p != NULL) {
                if (p->codigo == (unsigned int)tempCod) {
                    produtoExiste = 1;
                    break;
                }
                p = p->proximo;
            }

            // O codigo intrduzido nao existe 
            if (!produtoExiste) {
                printf("Produto com o codigo %d nao encontrado! A regressar ao menu...\n", tempCod);
                pausarEcra();
                continue;
            }

            codFiltro = (unsigned int)tempCod;
        }

        int usarDatas;
        printf("Filtrar por datas? (1-Sim / 0-Nao): ");

        // Foi introduzido algo que nao 1 ou 0
        if (!lerInteiro(&usarDatas) || (usarDatas != 0 && usarDatas != 1)) {
            printf("Opcao invalida! A regressar ao menu...\n");
            pausarEcra();
            continue;
        }

        // Inicializa os limites de datas altos o suficiente para nao interferir caso o utilizador nao escolha usar o filtro
        long dInicio = 0, dFim = 99999999;

        // Se o utilizador quiser usar datas os limites sao alterados
        if (usarDatas == 1) {
            char sIn[30];
            printf("Data Inicio (dd/mm/aaaa): ");
            lerString(sIn, sizeof(sIn));
            dInicio = converterDataParaNumero(sIn);

            // Caso a data nao seja introduzida no formato certo
            if (dInicio == 0) {
                printf("Data invalida! A regressar ao menu...\n");
                pausarEcra();
                continue;
            }

            char sFim[30];
            printf("Data Fim (dd/mm/aaaa): ");
            lerString(sFim, sizeof(sFim));
            dFim = converterDataParaNumero(sFim);

			// Caso a data nao seja introduzida no formato certo OU seja inferior à data de inicio
            if (dFim == 0 || dFim < dInicio) {
                printf("Data invalida ou anterior ao inicio! A regressar ao menu...\n");
                pausarEcra();
                continue;
            }
        }

        // Escreve o cabeçalho na consola 
        printf("\n%-8s | %-12s | %-15s | %-5s | %-10s\n", "Codigo", "Tipo", "Nome", "Qtd", "Faturado");
        printf("--------------------------------------------------------------------------\n");
        float totalGeral = 0.0f;

        // Procura todos os registos guardados
        ItemVenda* i = listaItens;
        while (i != NULL) {
            // Procura as vendas correspondentes a este item
            Venda* v = listaVendas;
            while (v != NULL && v->codigoVenda != i->codigoVenda) v = v->proximo;

            // Se existirem vendas vei ver se existe dentro do intervalo de datas 
            if (v != NULL && converterDataParaNumero(v->data) >= dInicio && converterDataParaNumero(v->data) <= dFim) {

                // Verifica se o item condiz com o filtro caso exista
                if (opcaoFiltro == 1 || i->codigoProduto == codFiltro) {

                    // Procura o nome e o tipo de produto para imprimir na consola
                    Produto* p = listaProdutos;
                    while (p != NULL && p->codigo != i->codigoProduto) p = p->proximo;

                    if (p != NULL) {
                        // Imprime a linha final 
                        printf("%-8u | %-12s | %-15s | %-5u | %.2f eur\n", p->codigo, p->tipo, p->nome, i->quantidade, i->custoTotal);
                        totalGeral += i->custoTotal;
                    }
                }
            }
            i = i->proximo;
        }

        printf("--------------------------------------------------------------------------\n");
        printf("TOTAL DA PESQUISA: %.2f euros\n", totalGeral);
        pausarEcra();

    } while (1);
}