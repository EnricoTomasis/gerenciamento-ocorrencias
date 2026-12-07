#ifndef UTILS_H
#define UTILS_H


#include "tipos.h"

void limpar_tela();

void retirar_enter(char *str);

void mostrar_mensagem(char *mensagem);

char *mostrar_situacao(viatura_t viatura);

char *mostrar_status(ocorrencia_t ocorrencia);

char *mostrar_tipo_viatura(uint8_t tipo);

char *mostrar_tipo_ocorrencia(uint8_t tipo);

uint32_t data_para_numero(data_t data);




#endif