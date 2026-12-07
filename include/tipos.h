#ifndef TIPOS_H
#define TIPOS_H



#include <stdbool.h>
#include <stdint.h>

#define T_STR   100

#define ON      1
#define OFF     0


typedef char string[T_STR];



// Data
typedef struct data {
    uint8_t dia;
    uint8_t mes;
    uint16_t ano;
} data_t;



// Viatura
typedef struct viatura {
    uint8_t codigo;
    uint8_t tipo;
    string fabricante;
    string modelo;
    uint16_t ano_fabricacao;
    float vlr_aquisicao;
    bool situacao;
} viatura_t;


// Ocorrência
typedef struct ocorrencia {
    uint8_t codigo;
    uint8_t tipo;
    data_t data;
    string nome;
    bool status;
     uint8_t codigo_viatura;
} ocorrencia_t;


// Nó viatura
typedef struct no_viatura {
    viatura_t viatura;
    struct no_viatura *prox;
} no_viatura_t;



// Nó ocorrência
typedef struct no_ocorrencia {
    ocorrencia_t ocorrencia;
    struct no_ocorrencia *prox;
} no_ocorrencia_t;


// Controle lista viaturas
typedef struct controle_lista_viaturas {
    no_viatura_t *primeiro;
    no_viatura_t *ultimo;
} controle_lista_viaturas_t;




// Controle lista ocorrências
typedef struct controle_lista_ocorrencias {
    no_ocorrencia_t *primeiro;
    no_ocorrencia_t *ultimo;
} controle_lista_ocorrencias_t;




#endif