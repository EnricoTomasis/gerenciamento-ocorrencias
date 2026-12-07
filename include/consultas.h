#ifndef CONSULTAS_H
#define CONSULTAS_H

#include "tipos.h"

no_viatura_t *verificar_viatura(no_viatura_t *lista, uint8_t codigo);

no_viatura_t *localizar_viatura_recursiva(no_viatura_t *lista, uint8_t codigo);

no_ocorrencia_t *verificar_ocorrencia(no_ocorrencia_t *lista, uint8_t codigo);




#endif