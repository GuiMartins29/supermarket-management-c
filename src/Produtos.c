#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "Produtos.h"
#include "Utils.h"

// Define limites da grelha de Tipos de Produto
#define MAX_TIPOS 50
#define TAM_TIPO 30

void guardarProdutos(Produto* listaProdutos) {
    FILE* ficheiro = fopen("produtos.dat", "wb"); //Abre o ficheiro para escrever em binario
    if (ficheiro != NULL) {
        Produto* atual = listaProdutos;
		// Percorre as posições da lista e escreve cada produto um a um
        while (atual != NULL) {
            fwrite(atual, sizeof(Produto), 1, ficheiro);
            atual = atual->proximo;
        }
        fclose(ficheiro);
    }
}

Produto* carregarProdutos() {
    FILE* ficheiro = fopen("produtos.dat", "rb"); // Lê o ficheiro binário
    if (ficheiro == NULL) return NULL; // Se nao existir ficheiro começa vazio

    Produto* cabeca = NULL; // Primeiro item da lista
    Produto* cauda = NULL;  // Ultimo item da lista 
    Produto temp;

    // Lê o ficheiro um item de cada vez e vai incrementando na lista
    while (fread(&temp, sizeof(Produto), 1, ficheiro) == 1) {
        Produto* novo = (Produto*)malloc(sizeof(Produto));
        *novo = temp;
        novo->proximo = NULL; // Como acabou de ser lido fica em "espera" para ser atribuida uma posição

        // Se o primeiro lugar ainda estiver vazio, o item lido assume esse lugar
        if (cabeca == NULL) {
            cabeca = novo;
            cauda = novo;
        }
        else {
			// Assume o ultimo lugar da lista e o item lido é colocado a seguir
            cauda->proximo = novo;
            cauda = novo;
        }
    }
    fclose(ficheiro);
    return cabeca; // Devolve o primeiro item da lista
}

void guardarTipos(char tipos[MAX_TIPOS][TAM_TIPO], int numTipos) { // Guarda os tipos num ficheiro .txt
    FILE* f = fopen("tipos_produtos.txt", "w");
    if (f != NULL) {
        // Escreve cada tipo numa linha nova
        for (int i = 0; i < numTipos; i++) fprintf(f, "%s\n", tipos[i]);
        fclose(f);
    }
}

void carregarTipos(char tipos[MAX_TIPOS][TAM_TIPO], int* numTipos) {
    *numTipos = 0;
	FILE* f = fopen("tipos_produtos.txt", "r"); // Abre o ficheiro .txt para ler
    if (f != NULL) {
        char linha[TAM_TIPO];
        // Le todas as linhas do ficheiro ate chegar ao fim
        while (fgets(linha, sizeof(linha), f)) {
            // Remove terminadores de nova linha (\r ou \n)
            linha[strcspn(linha, "\r\n")] = 0;

			if (strlen(linha) > 0 && *numTipos < MAX_TIPOS) { // Se a linha nao estiver vazia e ainda houver espaço na grelha de tipos guarda o tipo lido
                strcpy(tipos[(*numTipos)++], linha);
            }
        }
        fclose(f);
    }
}

int verificarTipoEmUso(Produto* listaProdutos, char* tipo) { // Não deixa apagar um tipo se existir algum produto associado
    Produto* p = listaProdutos;
    while (p != NULL) {
        if (strcmp(p->tipo, tipo) == 0) return 1; 
        p = p->proximo;
    }
    return 0; // Tipo livre, pode ser eliminado
}

void gerirTiposProduto(Produto* listaProdutos, int modoInline) { //Abre o submenu de gestão de tipos consoante o contexto (criação de produto ou menu principal)
    char tipos[MAX_TIPOS][TAM_TIPO];
    int numTipos = 0;
    int op;

    do {
        carregarTipos(tipos, &numTipos);
        limparEcra();

        if (modoInline) printf("\n--- GERIR TIPOS (A meio da criacao do produto) ---\n");
        else printf("\n--- GERIR TIPOS DE PRODUTO ---\n");

        if (numTipos == 0) {
            printf("Nenhum tipo registado no ficheiro.\n");
        }
        else {
            for (int i = 0; i < numTipos; i++) {
                printf("%d. %s\n", i + 1, tipos[i]);
            }
        }
        printf("------------------------------\n");
        printf("1. Criar tipo\n2. Editar tipo\n3. Excluir tipo\n");

        // Adapta o texto da saida dependendo de onde estava
        if (modoInline) printf("4. Voltar a criacao do produto\n");
        else printf("4. Voltar ao menu anterior\n");

        printf("Escolha: ");
        if (!lerInteiro(&op)) op = -1;

        if (op == 1) { // Criar tipo
            printf("\nNome do novo tipo: ");
            char novo[TAM_TIPO];
            lerString(novo, TAM_TIPO);

            // Verifica se nao existe nenhum tipo com este nome já
            int duplicado = 0;
            for (int i = 0; i < numTipos; i++) if (strcmp(tipos[i], novo) == 0) duplicado = 1;

            if (duplicado) printf("Este tipo ja existe!\n");
            else {
                strcpy(tipos[numTipos++], novo);
                guardarTipos(tipos, numTipos);
                printf("Tipo criado com sucesso!\n");
            }
            pausarEcra();

        }
		else if (op == 2) { // Editar tipo
            
            if (numTipos == 0) { // Se não existir nenhum tipo criado
                printf("\nNao ha tipos para editar.\n");
                pausarEcra(); continue;
            }
            int idx;
            printf("\nNumero do tipo a editar (1 a %d): ", numTipos);
            if (lerInteiro(&idx) && idx >= 1 && idx <= numTipos) {
                printf("Novo nome para '%s': ", tipos[idx - 1]);
                char novo[TAM_TIPO];
                lerString(novo, TAM_TIPO);

				int duplicado = 0; // Verifica se nao existe nenhum tipo com este nome já
                for (int i = 0; i < numTipos; i++) if (strcmp(tipos[i], novo) == 0) duplicado = 1;

                if (duplicado) printf("Este nome ja existe noutro tipo!\n");
                else {
                    // Percorre os produtos todos e se encontrar algum acoplado ao tipo antigo, faz a substituição para o novo
                    Produto* p = listaProdutos;
                    int produtosAtualizados = 0;
                    while (p != NULL) {
                        if (strcmp(p->tipo, tipos[idx - 1]) == 0) {
                            strcpy(p->tipo, novo);
                            produtosAtualizados++;
                        }
                        p = p->proximo;
                    }
                    if (produtosAtualizados > 0) guardarProdutos(listaProdutos);

                    // Guarda a alteração no próprio ficheiro dos tipos
                    strcpy(tipos[idx - 1], novo);
                    guardarTipos(tipos, numTipos);
                    printf("Atualizado! (Foram atualizados %d produtos existentes)\n", produtosAtualizados);
                }
            }
            else printf("Indice invalido!\n");
            pausarEcra();

        }
        else if (op == 3) { // Excluir tipo 
            if (numTipos == 0) {
                printf("\nNao ha tipos para excluir.\n");
                pausarEcra(); continue;
            }
            int idx;
            printf("\nNumero do tipo a excluir (1 a %d): ", numTipos);
            if (lerInteiro(&idx) && idx >= 1 && idx <= numTipos) {
                // Barreira de segurança que não deixa apagar tipos com ficheiros acoplados
                if (verificarTipoEmUso(listaProdutos, tipos[idx - 1])) {
                    printf("Ha produtos a usar este tipo!\n");
                }
                else {
                    printf("Tipo '%s' excluido!\n", tipos[idx - 1]);
                    // Desloca todos os tipos seguintes um slot para cima para preencher o buraco
                    for (int i = idx - 1; i < numTipos - 1; i++) strcpy(tipos[i], tipos[i + 1]);
                    numTipos--;
                    guardarTipos(tipos, numTipos);
                }
            }
            else printf("Indice invalido!\n");
            pausarEcra();
        }
    } while (op != 4);
}

void escolherTipoProduto(char* tipoDestino, Produto* listaProdutos) {
    char tipos[MAX_TIPOS][TAM_TIPO];
    int numTipos;
    int escolha;

    do {
        carregarTipos(tipos, &numTipos);

        printf("\n--- Escolha o Tipo de Produto ---\n");
        if (numTipos == 0) printf("Nenhum tipo registado.\n");

        for (int i = 0; i < numTipos; i++) {
            printf("%d. %s\n", i + 1, tipos[i]);
        }
        printf("%d. [Gerir Tipos de Produto]\n", numTipos + 1);
        printf("Opcao: ");

        if (!lerInteiro(&escolha)) escolha = -1;

        if (escolha >= 1 && escolha <= numTipos) {
            // Se existir um tipo alojado ao numero selcionado, copia esse tipo para o destino 
            strcpy(tipoDestino, tipos[escolha - 1]);
            break;
        }
        else if (escolha == numTipos + 1) { //O operador selecionou criar um novo tipo
            gerirTiposProduto(listaProdutos, 1);
            limparEcra();
            printf("\nA retomar a criacao do produto... Os dados que já inseriu estao guardados!\n");
        }
        else {// Nenhuma das anteriores se verificou
            printf("Escolha um numero valido.\n");
        }
    } while (1);
}

int verificarCodigoExiste(Produto* cabeca, unsigned int codigo) { // Corre a lista de produtos e verifica se já existe algum com o codigo que foi introduzido ou não
    Produto* atual = cabeca;
    while (atual != NULL) {
        if (atual->codigo == codigo) return 1;
        atual = atual->proximo;
    }
    return 0;
}

void inserirProduto(Produto** listaProdutos) {
    limparEcra();

    // Reserva memoria para o próximo item a ser criado
    Produto* novo = (Produto*)malloc(sizeof(Produto));
    if (novo == NULL) { printf("\nMemoria insuficiente!\n"); return; }

    printf("\n--- INSERIR NOVO PRODUTO ---\n");

    int codigoTemp;
    printf("Codigo (inteiro positivo): ");
    // Se o codigo for inteiro, positivo e ainda não exisir, o valor é aceite
    while (!lerInteiro(&codigoTemp) || codigoTemp <= 0 || verificarCodigoExiste(*listaProdutos, (unsigned int)codigoTemp)) {
        if (codigoTemp > 0 && verificarCodigoExiste(*listaProdutos, (unsigned int)codigoTemp))
            printf("Este codigo ja existe! Tente outro: ");
        else
            printf("Codigo invalido! Insira um inteiro positivo: ");
    }
    novo->codigo = (unsigned int)codigoTemp;

    printf("Nome: "); lerString(novo->nome, sizeof(novo->nome));
    printf("Marca: "); lerString(novo->marca, sizeof(novo->marca));

    // Abre o menu dinâmico de escolha do produto
    escolherTipoProduto(novo->tipo, *listaProdutos);

    printf("PVP (com IVA): ");
    float pvpTemp;
    while (!lerFloat(&pvpTemp) || pvpTemp < 0) {
        printf("Preco invalido! Insira um valor positivo: ");
    }
    novo->pvp = pvpTemp; // Guarda o valor inserido no produto
    novo->proximo = NULL; //Como o inserido vai ocupar a ultima posição, o seguinte fica vazio

    // Insere na lista, se for o primeiro assume a cabeça, caso contrário corre até ao fim da lista e entra lá
    if (*listaProdutos == NULL) *listaProdutos = novo; // Se for o primeiro
    else {
        Produto* atual = *listaProdutos;
        while (atual->proximo != NULL) atual = atual->proximo; // Corre ate ao fim da lista
        atual->proximo = novo; // Insere depois da ultima posição ocupada
    }

    printf("\nProduto inserido com sucesso!\n");
    guardarProdutos(*listaProdutos); // Salva no ficheiro
}

void listarProdutos(Produto* listaProdutos) {
    limparEcra();
    if (listaProdutos == NULL) { // Se a lista estiver vazia, nao tem nada para mostrar
        printf("\nNao ha produtos registados.\n");
        return;
    }

    int opListagem;
    printf("\n--- OPÇOES DE LISTAGEM ---\n");
    printf("1. Listar todos os produtos\n");
    printf("2. Listar por tipo de produto\n");
    printf("Escolha: ");

    if (!lerInteiro(&opListagem)) opListagem = -1;

    if (opListagem == 1) {
        // Como não foram aplicados filtros, imprime todos os itens da lista
        limparEcra();
        printf("\n--- LISTA DE TODOS OS PRODUTOS ---\n");
        printf("%-8s | %-20s | %-15s | %-15s | %-10s\n", "Codigo", "Nome", "Marca", "Tipo", "PVP");
        printf("--------------------------------------------------------------------------------\n");
        Produto* atual = listaProdutos;
        while (atual != NULL) {
            printf("%-8u | %-20s | %-15s | %-15s | %.2f euros\n", atual->codigo, atual->nome, atual->marca, atual->tipo, atual->pvp);
            atual = atual->proximo;
        }
    }
    else if (opListagem == 2) {
        //Foi selecionado algum filtro
        limparEcra();
        char tipos[MAX_TIPOS][TAM_TIPO];
        int numTipos = 0;
        carregarTipos(tipos, &numTipos); // mostra as opções de tipos que existem

        if (numTipos == 0) {
            printf("\nNenhum tipo registado no ficheiro.\n");
            return;
        }

        printf("\n--- Escolha o Tipo para Listar ---\n");
        for (int i = 0; i < numTipos; i++) {
            printf("%d. %s\n", i + 1, tipos[i]);
        }

        int escolhaTipo;
        printf("Opcao: ");
        if (lerInteiro(&escolhaTipo) && escolhaTipo >= 1 && escolhaTipo <= numTipos) {
            char tipoEscolhido[TAM_TIPO];
            strcpy(tipoEscolhido, tipos[escolhaTipo - 1]);

            limparEcra();
            printf("\n--- PRODUTOS DO TIPO: %s ---\n", tipoEscolhido);
            printf("%-8s | %-20s | %-15s | %-15s | %-10s\n", "Codigo", "Nome", "Marca", "Tipo", "PVP");
            printf("--------------------------------------------------------------------------------\n");

            Produto* atual = listaProdutos;
            int encontrados = 0;

            // Corre a lista toda á procura de produtos cujo tipo dê match com o selecionado
            while (atual != NULL) {
                if (strcmp(atual->tipo, tipoEscolhido) == 0) {
                    printf("%-8u | %-20s | %-15s | %-15s | %.2f euros\n", atual->codigo, atual->nome, atual->marca, atual->tipo, atual->pvp);
                    encontrados++;
                }
                atual = atual->proximo;
            }

            if (encontrados == 0) {
                printf("\nNao existe nenhum produto listado deste tipo.\n");
            }
        }
        else {
            printf("\nIndice invalido!\n");
        }
    }
    else {
        printf("\nOpcao invalida!\n");
    }
}

void atualizarPreco(Produto* listaProdutos) {
    limparEcra();
    if (listaProdutos == NULL) { printf("\nNao ha produtos registados.\n"); return; }

    int codigoTemp;
    printf("\n--- ATUALIZAR PRECO ---\nCodigo a atualizar: ");
    if (!lerInteiro(&codigoTemp)) return;

    Produto* atual = listaProdutos;
    while (atual != NULL) { // Procura algum produto com o codigo inserido
        if (atual->codigo == (unsigned int)codigoTemp) {
            printf("\nEncontrado: %s - Atual: %.2f\nNovo PVP: ", atual->nome, atual->pvp);
            float novoPreco;
            //Não deixa inserir um valor negativo
            while (!lerFloat(&novoPreco) || novoPreco < 0) printf("Invalido! Novo PVP: ");

            atual->pvp = novoPreco; // Carrega o novo preço para o produto 
            printf("Preco atualizado!\n");
            guardarProdutos(listaProdutos);
            return;
        }
        atual = atual->proximo;
    }
    printf("\nNao encontrado.\n");
}

void removerProduto(Produto** listaProdutos) {
    limparEcra();
    if (*listaProdutos == NULL) { printf("\nNao ha produtos registados.\n"); return; }

    int codigoTemp;
    printf("\n--- REMOVER PRODUTO ---\nCodigo a remover: ");
    if (!lerInteiro(&codigoTemp)) return;

	Produto* atual = *listaProdutos; 
    Produto* anterior = NULL;

    // Procura na lista o codigo inserido e guarda o anterior para depois reconstruir a lista sem o item removido
    while (atual != NULL && atual->codigo != (unsigned int)codigoTemp) {
        anterior = atual;
        atual = atual->proximo;
    }

    if (atual == NULL) { printf("\nNao encontrado.\n"); return; }

    // Se o item removido for o primeiro, manda o segundo para a posição cabeça
    if (anterior == NULL) *listaProdutos = atual->proximo;
    // Caso contrário o item anterior passa a apontar para o seguinte ao removido, ignorando assim o removido e mantendo a lista ligada
    else anterior->proximo = atual->proximo;

    free(atual); //Elimina o item que ficou solto na RAM
    printf("Produto removido!\n");
    guardarProdutos(*listaProdutos); // Atualiza ficheiro
}

void gerirProdutos(Produto** listaProdutos) {
    int opcao = 0;
    do {
        limparEcra();
        printf("\n========================================\n");
        printf("            GESTAO DE PRODUTOS            \n");
        printf("========================================\n");
        printf("1. Inserir novo produto\n");
        printf("2. Listar todos os produtos\n");
        printf("3. Atualizar preco de um produto\n");
        printf("4. Remover produto\n");
        printf("5. Gerir Tipos de Produto\n");
        printf("6. Voltar ao menu principal\n");
        printf("========================================\n");
        printf("Escolha uma opcao: ");

        if (!lerInteiro(&opcao)) opcao = -1;

        switch (opcao) {
        case 1: inserirProduto(listaProdutos); pausarEcra(); break;
        case 2: listarProdutos(*listaProdutos); pausarEcra(); break;
        case 3: atualizarPreco(*listaProdutos); pausarEcra(); break;
        case 4: removerProduto(listaProdutos); pausarEcra(); break;
        case 5: gerirTiposProduto(*listaProdutos, 0); break;
        case 6: break;
        default: printf("\nOpcao invalida!\n"); pausarEcra();
        }
    } while (opcao != 6);
}