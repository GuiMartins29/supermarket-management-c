#ifndef VENDAS_H
#define VENDAS_H
#include "Estruturas.h"


Venda* carregarVendas();
ItemVenda* carregarItens();
void gerirVendas(Venda** listaVendas, ItemVenda** listaItens, Produto* listaProdutos);

#endif 