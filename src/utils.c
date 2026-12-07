#include "../include/utils.h"
#include "../include/conf.h"


#include <string.h>
#include <stdlib.h>
#include <stdio.h>


void limpar_tela()
{
    system("clear");
}



void retirar_enter(char *str)
{
    *(str+strlen(str)-1) = '\0';
}

void mostrar_mensagem(char *mensagem)
{

  printf("\n*** %s ***\n", mensagem);
  getchar();
}

char *mostrar_situacao(viatura_t viatura)
{


    if (viatura.situacao == true)
        return SITUACAO_ATIVA;

    return SITUACAO_BAIXADA;
}

char *mostrar_status(ocorrencia_t ocorrencia)

{
    if (ocorrencia.status == true)
        return STATUS_ATENDIDA;

    return STATUS_PENDENTE;
}

char *mostrar_tipo_viatura(uint8_t tipo)
{
    if (tipo == TIPO_CARRO)
        return "CARRO";

    return "MOTO";


}



char *mostrar_tipo_ocorrencia(uint8_t tipo)
{
    switch (tipo) {
        case OCORRENCIA_ASSALTO:    return "ASSALTO";
        case OCORRENCIA_LATROCINIO: return "LATROCÍNIO";
        case OCORRENCIA_ROUBO:      return "ROUBO";
        case OCORRENCIA_FURTO:      return "FURTO";
        case OCORRENCIA_ACIDENTE:   return "ACIDENTE DE TRÂNSITO";
    }

    return "OUTROS";
}

uint32_t data_para_numero(data_t data)

{
    return data.ano * 10000 + data.mes * 100 + data.dia;
}