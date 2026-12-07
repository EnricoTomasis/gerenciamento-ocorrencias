#ifndef CONF_H
#define CONF_H

#include "tipos.h"

#define SITUACAO_ATIVA      "ATIVA"
#define SITUACAO_BAIXADA    "BAIXADA"

#define STATUS_ATENDIDA     "ATENDIDA"
#define STATUS_PENDENTE     "PENDENTE"


#define TIPO_CARRO          1
#define TIPO_MOTO           2



#define OCORRENCIA_ASSALTO      1
#define OCORRENCIA_LATROCINIO   2
#define OCORRENCIA_ROUBO        3
#define OCORRENCIA_FURTO        4
#define OCORRENCIA_ACIDENTE     5
#define OCORRENCIA_OUTROS       6


#define SAIDA_TELA          1
#define SAIDA_CSV           2
#define SAIDA_TXT           3


#define ARQ_VIATURAS        "./arquivos/viaturas.bin"
#define ARQ_OCORRENCIAS     "./arquivos/ocorrencias.bin"


#define PASTA_RELATORIOS    "./relatorios/"


#define VIATURAS_HTML       "./relatorios/viaturas.html"

#define OCORRENCIAS_HTML    "./relatorios/ocorrencias.html"

#define VIATURAS_CSV        "./relatorios/viaturas.csv"
#define OCORRENCIAS_CSV     "./relatorios/ocorrencias.csv"

#define VIATURAS_TXT        "./relatorios/viaturas.txt"
#define OCORRENCIAS_TXT     "./relatorios/ocorrencias.txt"



#define LOCALIZAR_RECURSIVA ON


#endif