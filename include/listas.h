#ifndef LISTAS_H
#define LISTAS_H

#include "tipos.h"

void inicializar_lista_viaturas(controle_lista_viaturas_t *viaturas);

void inicializar_lista_ocorrencias(controle_lista_ocorrencias_t *ocorrencias);

// Criar o dado
viatura_t criar_nova_viatura(no_viatura_t *lista);

ocorrencia_t criar_nova_ocorrencia(no_ocorrencia_t *lista);

// Criar o nó
no_viatura_t *criar_novo_no_viatura(viatura_t viatura);
no_ocorrencia_t *criar_novo_no_ocorrencia(ocorrencia_t ocorrencia);



// Inserir nó na lista
void inserir_no_lista_viatura(controle_lista_viaturas_t *controle, no_viatura_t *no_viatura);
void inserir_no_lista_ocorrencia(controle_lista_ocorrencias_t *controle, no_ocorrencia_t *no_ocorrencia);


// Remover nó da lista

void remover_viatura(controle_lista_viaturas_t *controle, uint8_t codigo);

void remover_ocorrencia(controle_lista_ocorrencias_t *controle, uint8_t codigo);

void remover_ocorrencias_viatura(controle_lista_ocorrencias_t *controle, uint8_t codigo_viatura);






#endif