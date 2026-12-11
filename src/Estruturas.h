#ifndef ESTRUTURAS_H
#define ESTRUTURAS_H

typedef struct Produto {
    unsigned int codigo;      
    char nome[50];            
    char marca[50];           
    char tipo[30];            
    float pvp;                
    struct Produto* proximo;  
} Produto;


typedef struct Venda {
    unsigned int codigoVenda; 
    char data[11];            
    float precoTotal;         
    unsigned int numItens;    
    struct Venda* proximo;    
} Venda;


typedef struct ItemVenda {
    unsigned int codigoVenda;   
    unsigned int codigoProduto; 
    unsigned int quantidade;    
    float custoTotal;           
    struct ItemVenda* proximo;  
} ItemVenda;

#endif 