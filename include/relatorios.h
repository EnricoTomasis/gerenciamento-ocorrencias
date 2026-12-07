#ifndef RELATORIOS_H
#define RELATORIOS_H

#include "tipos.h"
#include <stdio.h>

// Saída do relatório (tela, .csv ou .txt)
FILE *escolher_saida(int *saida);


void fechar_saida(FILE *fp, int saida);

// Mostrar dados
void mostrar_cabecalho_viatura(FILE *fp, int saida);

void mostrar_cabecalho_ocorrencia(FILE *fp, int saida);
void mostrar_dados_viatura(viatura_t viatura, FILE *fp, int saida);

void mostrar_dados_ocorrencia(ocorrencia_t ocorrencia, FILE *fp, int saida);


// Relatórios de viaturas

void listar_viaturas(no_viatura_t *lista, FILE *fp, int saida);
void listar_viaturas_ativas(no_viatura_t *lista, FILE *fp, int saida);
void listar_viaturas_por_modelo(no_viatura_t *lista, char *modelo, FILE *fp, int saida);

// Relatórios de ocorrências


void listar_ocorrencias(no_ocorrencia_t *lista, FILE *fp, int saida);

void listar_ocorrencias_atendidas(no_ocorrencia_t *lista, FILE *fp, int saida);

void listar_ocorrencias_pendentes(no_ocorrencia_t *lista, FILE *fp, int saida);

void listar_ocorrencias_por_tipo(no_ocorrencia_t *lista, uint8_t tipo, FILE *fp, int saida);



// Relatórios de atendimento
void listar_atendidas_por_viatura(no_ocorrencia_t *lista, uint8_t codigo_viatura, FILE *fp, int saida);
void listar_atendidas_por_tipo(no_ocorrencia_t *lista, uint8_t tipo, FILE *fp, int saida);
void listar_atendidas_por_data(no_ocorrencia_t *lista, data_t inicio, data_t fim, FILE *fp, int saida);




#endif