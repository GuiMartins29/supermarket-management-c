#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h> // Deteta a data atual automaticamente
#include "Vendas.h"
#include "Utils.h"

void guardarVendas(Venda* listaVendas) {
	FILE* ficheiro = fopen("vendas.dat", "wb"); // Abre o ficheiro para escrita em binário, se nao existir cria um novo
    if (ficheiro != NULL) {
        Venda* atual = listaVendas;
        while (atual != NULL) {
            fwrite(atual, sizeof(Venda), 1, ficheiro);
            atual = atual->proximo;
        }
        fclose(ficheiro);
    }
}

Venda* carregarVendas() {
	FILE* ficheiro = fopen("vendas.dat", "rb"); // Abre o ficheiro para leitura em binário
    if (ficheiro == NULL) return NULL;
    Venda* cabeca = NULL; Venda* cauda = NULL; Venda temp;
    while (fread(&temp, sizeof(Venda), 1, ficheiro) == 1) {
        Venda* novo = (Venda*)malloc(sizeof(Venda)); 
        *novo = temp; novo->proximo = NULL; 
        if (cabeca == NULL) { cabeca = novo; cauda = novo; } 
        else { cauda->proximo = novo; cauda = novo; }
    }
    fclose(ficheiro); return cabeca;
}

void guardarItens(ItemVenda* listaItens) {
	FILE* ficheiro = fopen("itens.dat", "wb"); // Abre o ficheiro para escrita em binário, se nao existir cria um novo
    if (ficheiro != NULL) {
		ItemVenda* atual = listaItens; // Começa no primeiro item da lista, e vai escrevendo um a um no ficheiro
        while (atual != NULL) {
            fwrite(atual, sizeof(ItemVenda), 1, ficheiro);
            atual = atual->proximo;
        }
        fclose(ficheiro);
    }
}

ItemVenda* carregarItens() {
	FILE* ficheiro = fopen("itens.dat", "rb"); // Abre o ficheiro para leitura em binário
    if (ficheiro == NULL) return NULL;
    ItemVenda* cabeca = NULL; ItemVenda* cauda = NULL; ItemVenda temp;
	while (fread(&temp, sizeof(ItemVenda), 1, ficheiro) == 1) { // Lê o ficheiro um item de cada vez e vai incrementando na lista
        ItemVenda* novo = (ItemVenda*)malloc(sizeof(ItemVenda));
        *novo = temp; novo->proximo = NULL;
        if (cabeca == NULL) { cabeca = novo; cauda = novo; }
        else { cauda->proximo = novo; cauda = novo; }
    }
    fclose(ficheiro); return cabeca;
}

int verificarVendaExiste(Venda* cabeca, unsigned int codigo) { // Nao deixa criar duas vendas com o mesmo codigo
    Venda* atual = cabeca;
    while (atual != NULL) {
        if (atual->codigoVenda == codigo) return 1;
        atual = atual->proximo;
    }
    return 0;
}

Produto* obterProdutoPorCodigo(Produto* cabeca, unsigned int codigo) { // Corre a lista de produtos e aponta para o produto correspondente ao codigo inserido para ir buscar o nome e o preço
    Produto* atual = cabeca;
    while (atual != NULL) {
        if (atual->codigo == codigo) return atual;
        atual = atual->proximo;
    }
    return NULL;
}

void recalcularTotaisVenda(Venda* venda, ItemVenda* listaItens) {
    venda->numItens = 0;
    venda->precoTotal = 0.0f;
    ItemVenda* atual = listaItens;
    while (atual != NULL) {
        // Soma o preço de todos os itens desta venda identificdos pelo codigo e soma tanto a quantidade total de itens como o preço de todos para dar o preço final da fatura
        if (atual->codigoVenda == venda->codigoVenda) {
            venda->numItens += atual->quantidade;
            venda->precoTotal += atual->custoTotal;
        }
        atual = atual->proximo;
    }
}

void editarItensVenda(Venda* venda, ItemVenda** listaItens, Produto* listaProdutos) { // Permite que sejam alterados exclusivamente o numero de unidades ou um produto, não permite alterar o codigo da venda ou o valor diretamente
    int codProd;
    do {
        printf("\nCodigo do Produto para alterar ou adicionar (0 para sair da edicao): ");
        if (!lerInteiro(&codProd)) continue;
        if (codProd == 0) break; // Sai do ciclo e volta ao recibo

        // Verifica se o produto existe
        Produto* prod = obterProdutoPorCodigo(listaProdutos, codProd);
        if (!prod) {
            printf("[ERRO] Produto nao encontrado.\n");
            continue;
        }

        // Verifica se este produto ja existe nesta venda e descobre se é para editar ou adicionar
        ItemVenda* atual = *listaItens;
        ItemVenda* ant = NULL;
        ItemVenda* alvo = NULL;
        ItemVenda* antAlvo = NULL;

        while (atual != NULL) {
            if (atual->codigoVenda == venda->codigoVenda && atual->codigoProduto == (unsigned int)codProd) {
                alvo = atual;    // Encontra a posição o item (venda) 
				antAlvo = ant;   // Guarda a posição do item anterior para depois poder remover o item caso seja necessário
                break;
            }
            ant = atual;
            atual = atual->proximo;
        }

        if (alvo) {
            // Caso o produto seja encontrado na venda
            printf("O produto '%s' ja esta na venda. (Quantidade atual: %u)\n", prod->nome, alvo->quantidade);
            printf("Nova quantidade (Insira 0 para REMOVER o produto): ");
            int novaQtd;

            if (!lerInteiro(&novaQtd) || novaQtd < 0) {
                printf("Quantidade invalida.\n");
                continue;
            }

            if (novaQtd == 0) {
				// Remove o item da lista de itens da venda
                if (antAlvo == NULL) *listaItens = alvo->proximo;
                else antAlvo->proximo = alvo->proximo;
                free(alvo);
                printf("Produto removido com sucesso!\n");
            }
            else {
                // Apenas altera a quantidade e recalcula o subtotal dessa linha
                alvo->quantidade = (unsigned int)novaQtd;
                alvo->custoTotal = novaQtd * prod->pvp;
                printf("> Quantidade atualizada para %d!\n", novaQtd);
            }
        }
        else {
            // Caso o produto nao esteja na venda, prepara para adicionar um novo
            printf("O produto '%s' nao esta nesta venda.\n", prod->nome);
            printf("Quantidade a adicionar (0 para cancelar): ");
            int novaQtd;
            if (!lerInteiro(&novaQtd) || novaQtd <= 0) continue;

            ItemVenda* novo = (ItemVenda*)malloc(sizeof(ItemVenda));
            if (novo) {
                novo->codigoVenda = venda->codigoVenda;
                novo->codigoProduto = prod->codigo;
                novo->quantidade = (unsigned int)novaQtd;
                novo->custoTotal = novaQtd * prod->pvp;
                novo->proximo = NULL;

                // Entra no fim da lista
                if (*listaItens == NULL) *listaItens = novo;
                else {
                    ItemVenda* it = *listaItens;
                    while (it->proximo) it = it->proximo;
                    it->proximo = novo;
                }
                printf("Novo produto adicionado a venda!\n");
            }
        }
    } while (1);
}


void registarVenda(Venda** listaVendas, ItemVenda** listaItens, Produto* listaProdutos) { // Regista uma nova venda
    limparEcra();
    if (listaProdutos == NULL) {
        printf("\nNao pode registar vendas sem ter produtos no sistema!\n");
        return;
    }

    Venda* novaVenda = (Venda*)malloc(sizeof(Venda));
    if (novaVenda == NULL) return;

    printf("\n--- REGISTAR NOVA VENDA ---\n");

    int codVenda;
    printf("Codigo da Venda: ");
	while (!lerInteiro(&codVenda) || codVenda <= 0 || verificarVendaExiste(*listaVendas, (unsigned int)codVenda)) { // nao deixa duplicar codigos de venda ou inserir valores negativos
        printf("Codigo invalido ou ja existente. Tente outro: ");
    }
    novaVenda->codigoVenda = (unsigned int)codVenda;

    // vai buscar a data atual para agilizar o processo
    time_t t = time(NULL);
    struct tm tm = *localtime(&t); 
    char dataAtual[15];
    // Formata os numeros para um formato de data 
    sprintf(dataAtual, "%02d/%02d/%04d", tm.tm_mday, tm.tm_mon + 1, tm.tm_year + 1900);

    printf("Data atual detetada: %s\n", dataAtual);
    printf("Deseja usar esta data? (1-Sim / 0-Alterar): ");
    int usarAtual = 1;
    while (!lerInteiro(&usarAtual) || (usarAtual != 0 && usarAtual != 1)) {
        printf("Escolha 1 para Sim ou 0 para Alterar: ");
    }

    if (usarAtual == 1) {
        strcpy(novaVenda->data, dataAtual);
    }
    else {
        // Se o utilizador quiser inserir manualmente o buffer é limpo
        char bufferData[100];
        printf("Insira a data manualmente (dd/mm/aaaa): ");
        lerString(bufferData, sizeof(bufferData));
        strncpy(novaVenda->data, bufferData, sizeof(novaVenda->data) - 1);
        novaVenda->data[sizeof(novaVenda->data) - 1] = '\0';
    }

    novaVenda->precoTotal = 0.0f;
    novaVenda->numItens = 0;
    novaVenda->proximo = NULL;

    // Vai introduzindo na venda produto a produto ate terminar a venda e sair do ciclo
    int adicionarMais = 1;
    do {
        printf("\n- Adicionar Produto a Venda -\n");
        int codProduto;
        printf("Codigo do Produto (ou 0 para fechar esta venda): ");

        if (!lerInteiro(&codProduto)) {
            printf("Entrada invalida!\n");
            continue;
        }

        // Operador quis terminar o recibo
        if (codProduto == 0) break;

        // Valida o stock de produtos registados
        Produto* prod = obterProdutoPorCodigo(listaProdutos, (unsigned int)codProduto);
        if (prod == NULL) {
            printf("Produto nao encontrado! Tente outro codigo.\n");
            continue;
        }

        int qtd;
        printf("Quantidade de '%s' (%.2f euros/unidade): ", prod->nome, prod->pvp);
        while (!lerInteiro(&qtd) || qtd <= 0) {
            printf("Quantidade invalida! Insira um valor positivo: ");
        }

		// Cria uma nova linha de item para a venda e insere na lista global de itens do sistema
        ItemVenda* novoItem = (ItemVenda*)malloc(sizeof(ItemVenda));
        if (novoItem != NULL) {
            novoItem->codigoVenda = novaVenda->codigoVenda;
            novoItem->codigoProduto = prod->codigo;
            novoItem->quantidade = (unsigned int)qtd;
            novoItem->custoTotal = prod->pvp * qtd;
            novoItem->proximo = NULL;

            // Insere na lista global de todos os itens do sistema
            if (*listaItens == NULL) *listaItens = novoItem;
            else {
                ItemVenda* atualItem = *listaItens;
                while (atualItem->proximo != NULL) atualItem = atualItem->proximo;
                atualItem->proximo = novoItem;
            }

            // Atualiza o cabecalho da venda
            novaVenda->numItens += (unsigned int)qtd;
            novaVenda->precoTotal += novoItem->custoTotal;

            printf("> Adicionado com sucesso: %d x %s = %.2f euros\n", qtd, prod->nome, novoItem->custoTotal);
        }

        printf("\nDeseja adicionar mais produtos a esta venda? (1-Sim / 0-Nao): ");
        while (!lerInteiro(&adicionarMais) || (adicionarMais != 0 && adicionarMais != 1)) {
            printf("[ERRO] Escolha 1 (Sim) ou 0 (Nao): ");
        }

    } while (adicionarMais == 1);

    // Se a venda nao tiver items cancela a venda e elimina o recibo
    if (novaVenda->numItens == 0) {
        printf("\nNenhum produto foi associado. Venda cancelada.\n");
        free(novaVenda);
        return;
    }

    // Guarda o recibo na lista global de vendas
    if (*listaVendas == NULL) *listaVendas = novaVenda;
    else {
        Venda* atualVenda = *listaVendas;
        while (atualVenda->proximo != NULL) atualVenda = atualVenda->proximo;
        atualVenda->proximo = novaVenda;
    }

    printf("\nVenda %u finalizada! Total: %.2f euros\n", novaVenda->codigoVenda, novaVenda->precoTotal);

    // Grava nos ficheiros
    guardarVendas(*listaVendas);
    guardarItens(*listaItens);
}

void listarVendas(Venda** listaVendas, ItemVenda** listaItens, Produto* listaProdutos) {

    // Verfica todas as faturas e faz novamente o calculo da quantidade de itens e do proço total para o caso de terem sido efetuadas edições
    Venda* reparador = *listaVendas;
    while (reparador != NULL) {
        recalcularTotaisVenda(reparador, *listaItens);
        reparador = reparador->proximo;
    }

    int op = -1;
    do {
        limparEcra();
        if (*listaVendas == NULL) {
            printf("\nNao ha vendas registadas.\n");
            pausarEcra();
            return;
        }

        printf("\n--- LISTA GERAL DE VENDAS ---\n");
        printf("%-10s | %-12s | %-10s | %-15s\n", "Cod. Venda", "Data", "Qtd Itens", "Total (euros)");
        printf("-------------------------------------------------------\n");

        Venda* atual = *listaVendas;
        while (atual != NULL) {
            printf("%-10u | %-12s | %-10u | %.2f\n",
                atual->codigoVenda, atual->data, atual->numItens, atual->precoTotal);
            atual = atual->proximo;
        }

        // Permite ver mais sobre a venda, editala, ou sair
        printf("\n=======================================\n");
        printf("1. Ver detalhes / Editar uma Venda\n");
        printf("0. Voltar ao menu principal\n");
        printf("Escolha: ");

        if (!lerInteiro(&op)) op = -1;

        if (op == 1) {
            int codProcura;
            printf("\nInsira o Codigo da Venda: ");
            if (lerInteiro(&codProcura)) {

                // Procura o codigo de venda na lista
                Venda* v = *listaVendas;
                Venda* vendaAlvo = NULL;
                while (v != NULL) {
                    if (v->codigoVenda == (unsigned int)codProcura) { vendaAlvo = v; break; }
                    v = v->proximo;
                }

                if (vendaAlvo != NULL) {
                    limparEcra();
                    // Mostra os detalhes da venda
                    printf("\n--- RECIBO DA VENDA %u ---\n", vendaAlvo->codigoVenda);
                    printf("Data: %s\n", vendaAlvo->data);
                    printf("------------------------------------------------------------\n");
                    printf("%-8s | %-20s | %-5s | %-10s\n", "Codigo", "Produto", "Qtd", "Subtotal");

                    ItemVenda* it = *listaItens;
                    while (it != NULL) {
                        if (it->codigoVenda == vendaAlvo->codigoVenda) {
                            // Vai buscar o nome do produto 
                            Produto* p = obterProdutoPorCodigo(listaProdutos, it->codigoProduto);
                            char nomeApresentar[25] = "Desconhecido";
                            if (p != NULL) strncpy(nomeApresentar, p->nome, 20);

                            printf("%-8u | %-20s | %-5u | %.2f eur\n", it->codigoProduto, nomeApresentar, it->quantidade, it->custoTotal);
                        }
                        it = it->proximo;
                    }
                    printf("------------------------------------------------------------\n");
                    printf("TOTAL A PAGAR: %.2f euros (Qtd Itens: %u)\n", vendaAlvo->precoTotal, vendaAlvo->numItens);

                    // Editar a venda
                    int editar;
                    printf("\nDeseja alterar os produtos desta venda? (1-Sim / 0-Nao): ");
                    lerInteiro(&editar);
                    if (editar == 1) {
                        // Chama a funcao de edicao
                        editarItensVenda(vendaAlvo, listaItens, listaProdutos);

                        // Recalcula tudo depois das alteracoes 
                        recalcularTotaisVenda(vendaAlvo, *listaItens);

                        // Grava nos ficheiros
                        guardarVendas(*listaVendas);
                        guardarItens(*listaItens);
                    }
                }
                else {
                    printf("\nVenda %d nao encontrada.\n", codProcura);
                    pausarEcra();
                }
            }
        }
    } while (op != 0);
}

void gerirVendas(Venda** listaVendas, ItemVenda** listaItens, Produto* listaProdutos) {
    int opcao = 0;
    do {
        limparEcra();
        printf("\n========================================\n");
        printf("            GESTAO DE VENDAS            \n");
        printf("========================================\n");
        printf("1. Registar nova venda\n");
        printf("2. Listar e Editar vendas\n");
        printf("3. Voltar ao menu principal\n");
        printf("========================================\n");
        printf("Escolha uma opcao: ");

        if (!lerInteiro(&opcao)) opcao = -1;

        switch (opcao) {
        case 1: registarVenda(listaVendas, listaItens, listaProdutos); pausarEcra(); break;
        case 2: listarVendas(listaVendas, listaItens, listaProdutos); break;  // Envia todas as listas para se poder ver e editar os recibos
        case 3: break;
        default: printf("\n[ERRO] Opcao invalida!\n"); pausarEcra();
        }
    } while (opcao != 3);
}